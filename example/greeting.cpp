__declspec(noinline) int CountLetters(const char* text)
{
    int count = 0;
    while (text[count] != '\0')
        ++count;
    return count;
}

extern "C" __declspec(dllexport) int DescribeNumber(int number)
{
    if (number < 0)
        return CountLetters("negative") - number;
    return CountLetters("positive or zero") + number;
}
