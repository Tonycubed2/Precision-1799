# Merge notes — Precision (your build)

Base: author's newly-released source (2026-08-27 drop).

## Kept from the new release
- Skyrim 1.7.99 hook offsets / `AEOffsetSince1799()` compatibility helper
- CommonLibSSE-NG 6.x / v3.4.0 API migration (CFilter -> raw uint32_t, hkContactPointMaterial rename, C++23, <coroutine> include)
- `Actor::IsDead()` -> `GetLifeState()` fix (essential/protected NPCs no longer misreported as dead)
- Guard blocking old (<2.0) "Accuracy" plugin versions from grabbing the Precision API
- Bundled extern/glm (fully populated, not just an empty submodule folder)

## Fixed on top (regression in the new release)
`src/Hooks.cpp` — two spots in the ragdoll root-motion / warp-correction code had an
operator-precedence bug introduced during the C++23 refactor:

    if (int32_t rootIndex = a_driver->ragdoll->boneToRigidBodyMap[0] >= 0) {

`>=` binds tighter than `=`, so `rootIndex` was being assigned a bool (0/1) instead of
the actual bone-to-rigidbody index, then used directly as an array subscript into
`rigidBodies[]`. Restored to the original, correct form:

    if (const int32_t rootIndex = a_driver->ragdoll->boneToRigidBodyMap[0]; rootIndex >= 0) {

Same fix applied to the second occurrence (the `index` variable in the per-bone warp loop).

## Unchanged
- Everything else is byte-identical to the author's release (Settings, Papyrus, Events,
  render/*, HitRefs, PendingHit, AttackTrail, ModAPI, Offsets.h, etc. were already
  identical between your old build and the new release).
- Version number left at whatever the author's CMakeLists.txt has (2.0.4) — bump it
  yourself if you want your build to report a different version string.

## Fixed on top (2026-11-10): CommonLibSSE-NG 6.7.0 vtable slot
CommonLibSSE-NG 6.7.0 declares one virtual function too many in `TESObjectREFR` (around slot 0x88;
fixed upstream in 6.7.1), so every `TESObjectREFR` / `Actor` virtual from there on is called one slot
too late on SE and AE. In Precision that hit five calls:

| Where | Called | Actually ran |
|---|---|---|
| `ActiveActor::CheckInCombat` | `actor->IsInCombat()` | `Actor::UpdateCombat` |
| `ContactListener::ContactPointCallback` | `attackerActor->IsInCombat()` | `Actor::UpdateCombat` |
| `PrecisionHandler::CheckActorInCombat` | `actor->IsInCombat()` | `Actor::UpdateCombat` |
| `PendingHit::Run` (2x) | `targetActor->IsDead()` | `TESObjectREFR::CreateAnimNoteReceiver` |

Checked against the Character vtable of SkyrimSE.exe 1.5.97 (VTABLE_Character 261397) and 1.6.1170
(207886): IsDead is slot 0x99 (SE 36484 / AE 37483), IsInCombat slot 0xE3 (SE 37609 / AE 38562).
`src/GameCalls.h` calls those two by Address Library ID. The earlier `Actor::IsDead()` ->
`GetLifeState()` change in `Hooks.cpp` was the same fault (its comment is corrected). A scan of the
built DLL shows no other virtual call in the affected slot range.
