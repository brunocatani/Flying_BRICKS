#include "PCH.h"

#include "ScissorsLink.h"

#include <SCISSORS/Discovery.h>
#include <SCISSORS/Hits.h>

#include <atomic>

namespace flying_bricks::scissors_link
{
    namespace
    {
        namespace hits = scissors::api::hits;

        std::atomic<const hits::Api*> s_hits{ nullptr };
    }

    void connect() noexcept
    {
        if (s_hits.load(std::memory_order_acquire)) {
            return;
        }
        const auto module = GetModuleHandleW(scissors::api::kModuleName);
        if (!module) {
            spdlog::info("SCISSORS is not loaded; hits carry no notes");
            return;
        }
        const auto query = reinterpret_cast<scissors::api::QueryInterfaceV1>(GetProcAddress(module, scissors::api::kQueryExportName));
        const hits::Api* table = nullptr;
        if (const auto status = scissors::api::acquire(query, table); status != scissors::api::Status::Ok) {
            spdlog::warn("SCISSORS does not serve Hits {}.{} (status {}); it sizes held and lethal hits by their damage number",
                hits::kMajor, hits::kMinor, static_cast<unsigned>(status));
            return;
        }
        s_hits.store(table, std::memory_order_release);
        spdlog::info("SCISSORS Hits {}.{} bound: held and lethal hits carry notes", hits::kMajor, hits::kMinor);
    }

    void note(const RE::HitData& hit, bool noWound, float ownDamage) noexcept
    {
        const auto* table = s_hits.load(std::memory_order_acquire);
        const auto target = table ? hit.target.get() : nullptr;
        if (!target) {
            return;
        }
        hits::HitNote value;
        value.targetFormId = target->GetFormID();
        value.location = { hit.impactData.location.x, hit.impactData.location.y, hit.impactData.location.z };
        if (noWound) {
            value.flags |= static_cast<std::uint32_t>(hits::HitFlag::NoWound);
        }
        if (ownDamage >= 0.0F) {
            value.flags |= static_cast<std::uint32_t>(hits::HitFlag::EffectDamage);
            value.effectDamage = ownDamage;
        }
        table->noteHit(&value);
    }
}
