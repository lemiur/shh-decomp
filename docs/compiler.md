# VC8 `/Od /Ob1`: what shapes a frame

Notes on how the original compiler lays out a function's stack frame, measured against retail. A frame that is
larger than ours, or locals in other slots, is source shape: these are the causes found so far.

## An inline function it does not expand still takes room in its callers

`/Ob1` expands functions declared `inline` (in-class bodies included) when its heuristics allow. When it declines
(the body loops, or is large), the function is emitted as a COMDAT and called, **but every caller's frame still
reserves the function's locals**. The caller shows bytes it never touches.

- The map's `f i` flag marks any COMDAT (every template instance has it), so it does not tell an inline function
  from an ordinary one. The caller's frame does: reserved bytes it never touches.
- `TArray<T>::Reset` is inline: `operator=`, `TStdFileHandle::Reset` and `TTimerManager::OnMapUnload` reserve its
  locals. `TArray<T>::Erase` and `TArray<T>::Remove` are not: their `/Od` callers call them with no such room. (An
  `/O2 /Ob2` unit expands them anyway, since `/Ob2` inlines any function, so an optimised caller is no evidence.)
- `TProperty_GroupInterface`'s destructor is an in-class inline body
  (`if (m_bDestroyChildren) ClearAndDelete(dChild);`): every `TProperty_GroupList<T>` destructor reserves 0x14
  bytes for it, whatever `T` is.
- `TXMLPropertyTextStream::FindChild` is inline: the text readers reserve 8 bytes for its current node and child.
- Each script character's constructor (`char_script_Nurse(TScriptCharacterDef*)`) is an in-class one-liner that
  VC8 calls rather than expands; `TScriptCharacterDefImpl<X>::Construct` reserves its locals, so `Construct`'s
  frame differs per character.

To test a candidate, compile a probe with the real compiler and `/FAs`, and compare the frame:
`cl /c /Od /Ob1 /Oy /GF /EHsc /GR- /GS- /arch:SSE2 /FAs probe.cpp` (from Git Bash, set `MSYS_NO_PATHCONV=1`).
The listing gives every local's offset (`_walk$4866 = -8`) above the function's `PROC` line.

## An inline function's parameter gets a slot after the caller's temporaries

An inline function's value parameter bound to an expression is a stack slot, allocated when the call is
expanded, so it sits below the temporaries that computed the argument. A local that holds the same value is
allocated with the other named locals instead. `TArray<T>::Add(const TArray&)` computes
`Length() + other.Length()` into a slot below both temporaries: it is `Reserve`'s parameter, not a local.
A parameter bound to a plain variable or a constant takes no slot.

## Local names order the slots

Named locals are ordered by name, not by declaration. When two locals are swapped against retail, the original
used other names. The X360 debug PDB (`Slayer_d.pdb`) keeps the locals that `Slayer_r.pdb` optimised away:
`TArray::operator=` loops with `walk` and `end`.
