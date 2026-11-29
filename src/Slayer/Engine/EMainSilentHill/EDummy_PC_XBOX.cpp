bool ExecuteImpl(bool bStandalone, char (&commandLine)[32], char (&platformData)[4096]);

// Forward the shell arguments to the PC entry point.
extern "C" bool Execute(bool bStandalone, char (&commandLine)[32], char (&platformData)[4096]) // FUNCTION: SHH 0x111bb920
{
	return ExecuteImpl(bStandalone, commandLine, platformData);
}
