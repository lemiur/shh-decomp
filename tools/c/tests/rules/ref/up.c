/* Fixture for tools/c/tests/run.cmd: the upstream text of src/vendored/up.c. */
static volatile int upstream_counter;
int up_get(void)
{
	return upstream_counter;
}
