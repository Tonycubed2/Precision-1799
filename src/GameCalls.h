#pragma once

// Actor virtual functions called by Address Library ID instead of through CommonLib's declarations.
//
// Precision is built with CommonLibSSE-NG 6.7.0 (C:\dllmaker\CommonLibSSE-NG-6.7.0): it carries its own
// Havok types (Havok/Havok.h) that newer CommonLib versions also define, under other names.
// 6.7.0 declares one virtual function too many in TESObjectREFR (fixed in 6.7.1), so every
// TESObjectREFR / Actor virtual from slot 0x88 on is called one slot too late on SE and AE:
//   actor->IsDead()      called slot 0x9A = TESObjectREFR::CreateAnimNoteReceiver
//   actor->IsInCombat()  called slot 0xE4 = Actor::UpdateCombat
// Checked against the Character vtable of SkyrimSE.exe 1.5.97 (VTABLE_Character 261397) and
// 1.6.1170 (207886): IsDead is slot 0x99, IsInCombat slot 0xE3, and they hold the functions below.
namespace GameCalls
{
	// Actor::IsDead (slot 0x99): SE 36484, AE 37483
	inline bool IsDead(RE::Actor* a_actor, bool a_notEssential = true)
	{
		using func_t = bool (*)(RE::Actor*, bool);
		static REL::Relocation<func_t> func{ RELOCATION_ID(36484, 37483) };
		return func(a_actor, a_notEssential);
	}

	// Actor::IsInCombat (slot 0xE3): SE 37609, AE 38562
	inline bool IsInCombat(RE::Actor* a_actor)
	{
		using func_t = bool (*)(RE::Actor*);
		static REL::Relocation<func_t> func{ RELOCATION_ID(37609, 38562) };
		return func(a_actor);
	}
}
