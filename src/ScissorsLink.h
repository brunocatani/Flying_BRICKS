#pragma once

namespace RE
{
    class HitData;
}

// What Flying BRICKS tells SCISSORS about a hit whose damage number no longer says how hard the round
// struck: a token so the engine still plays the impact of a round the armor held, or the target's whole
// health so a lethal hit kills. SCISSORS sizes wounds, blood and the body's push by the hit's damage, and
// reads the note (its Hits interface) in place of the number. Without SCISSORS nothing is sent.
//
// Thread model: connect() runs once on the game's main thread; note() runs on hit threads and reads the
// table pointer connect() published.
namespace flying_bricks::scissors_link
{
    void connect() noexcept;

    // noWound: the armor held the round. ownDamage: the health damage the hit dealt by its own force
    // before its number was raised; negative when the number was not raised.
    void note(const RE::HitData& hit, bool noWound, float ownDamage) noexcept;
}
