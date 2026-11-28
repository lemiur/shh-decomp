/* Fixture for tools/c/tests/run.cmd: the upstream text of src/vendored/up.c. */
static volatile int upstream_counter;
static volatile int added_by_us;
int up_get(void)
{
	return upstream_counter + added_by_us;
}
