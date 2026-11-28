// Fixture for tools/c/tests/run.cmd (the rules totals): not project source; the addresses are made up.
struct TA { int a; int Get(); int Get2(); };
int TA::Get() // FUNCTION: SHH 0x10001000
{
	return *(int*)((char*)this + 4);
}
int TA::Get2() // FUNCTION: SHH 0x10001010
{
	return a;
}
