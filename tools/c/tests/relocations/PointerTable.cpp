namespace StdAudio
{
struct StdAudioSelector
{
    static const char* const* GetSelectionTypeNames();
};
}

static const char* selectionTypeNames[] = {
    "Random",
    "RandomNoRepeat",
#ifdef SHH_TEST_WRONG_POINTER
    "Random",
#else
    "Sequential",
#endif
    0
};

const char* const* StdAudio::StdAudioSelector::GetSelectionTypeNames() // STUB: SHH 0x10c5d070
{
    return selectionTypeNames;
}
