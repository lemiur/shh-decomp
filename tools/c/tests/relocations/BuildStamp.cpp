// Build stamps (compare.h): DescribeEngine is listed in config\stamp-masks.tsv, so its __DATE__ and __TIME__
// referents compare by shape. SHH_TEST_STAMPS_SWAPPED passes them in the other order, and SHH_TEST_NOT_A_STAMP passes
// a string of a date's length that is not one: both must fail.
struct TString
{
	TString(char* pFormat, ...);
	~TString();
	TString& operator=(const TString& other);

	char* m_pData;
};

struct TSoundAPI
{
	void DescribeEngine(TString& tsDesc);
};

void TSoundAPI::DescribeEngine(TString& tsDesc) // STUB: SHH 0x10c7fa20
{
#if defined(SHH_TEST_STAMPS_SWAPPED)
	tsDesc = TString("[StdAudio] Release mode, built on %s %s", __TIME__, __DATE__);
#elif defined(SHH_TEST_NOT_A_STAMP)
	tsDesc = TString("[StdAudio] Release mode, built on %s %s", "Oct 22 20O8", __TIME__);
#else
	tsDesc = TString("[StdAudio] Release mode, built on %s %s", __DATE__, __TIME__);
#endif
}
