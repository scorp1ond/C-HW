#include <iostream>

// task 1
int my_strcmp(const char* a, const char* b)
{
    while (*a != '\0' && *a == *b)
    {
        a++;
        b++;
    }

    return static_cast<unsigned char>(*a) - static_cast<unsigned char>(*b);
}

// task 2
bool is_palindrome(const char* text)
{
    const char* left = text;
    const char* right = text;

    while (*right != '\0')
        right++;

    while (left < right)
    {
        const char* next = left + 1;
        while (next < right && (*next & 0xC0) == 0x80)
            next++;

        const char* last = right - 1;
        while (last > left && (*last & 0xC0) == 0x80)
            last--;

        if (next - left != right - last)
            return false;

        for (int i = 0; left + i < next; i++)
            if (*(left + i) != *(last + i))
                return false;

        left = next;
        right = last;
    }

    return true;
}

int main()
{
    std::cout << "abc, abc: " << my_strcmp("abc", "abc") << '\n';
    std::cout << "abc, abd: " << my_strcmp("abc", "abd") << '\n';
    std::cout << "abd, abc: " << my_strcmp("abd", "abc") << '\n';

    char text[256];
    std::cout << "enter text: ";
    if (!std::cin.getline(text, sizeof(text)))
        return 0;

    if (is_palindrome(text))
        std::cout << "palindrome\n";
    else
        std::cout << "not a palindrome\n";
}
