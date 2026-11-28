// Fixture for tools/c/tests/run.cmd (the rules totals): not project source; the addresses are made up.
struct TB { int b; int Get(); int Get2(); int Get3(); };
int TB::Get() // FUNCTION: SHH 0x10002000 // MATCH-PENDING: R4, test
{
	return b;
}
int TB::Get2() // FUNCTION: SHH 0x10002010
{
	return b;
}
int TB::Get3() // FUNCTION: SHH 0x10002020
{
	return b;
}
