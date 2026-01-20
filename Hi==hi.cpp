#include <iostream>
#include <string>
#include <cctype>


// This function compares two strings (s1 and s2) without
// caring about upper-case or lower-case letters.
int strcmp_case_insensitive(const std::string& s1,
    const std::string& s2)
{
    
    std::size_t i = 0;

	// Loop until we reach the end of one or both strings, using i in the loop to find the ends of the strings 
    while (true) {
        bool end1 = (i >= s1.size());
        bool end2 = (i >= s2.size());

        // If both strings ended at the same time -> they are equal
        if (end1 && end2) {
            return 0;
        }
        // If one string ended before the other, the shorter one is "less"
        if (end1 && !end2) {
            return -1;
        }
        if (!end1 && end2) {
            return 1;
        }

        // Get the current characters from each string
        unsigned char c1 = static_cast<unsigned char>(s1[i]);
        unsigned char c2 = static_cast<unsigned char>(s2[i]);

        // Convert them to lower case so that 'H' and 'h' look the same
        char lc1 = static_cast<char>(std::tolower(c1));
        char lc2 = static_cast<char>(std::tolower(c2));

        // If the lower-case characters are different, we can decide which is "less"
        if (lc1 < lc2) {
            return -1;
        }
        if (lc1 > lc2) {
            return 1;  
        }

		// If they are equal, add 1 to the index and continue the loop
        ++i;
    }
}

// Helper function that prints one comparison result.
void print_comparison(const std::string& a,
    const std::string& b)
{
    int result = strcmp_case_insensitive(a, b);

    std::cout << "The comparison of \"" << a
        << "\" and \"" << b
        << "\" returns " << result << ".\n";
}

int main()
{
    // Basic tests

    print_comparison("Hi", "hi");          // should print 0

    print_comparison("String one", "string two");  // negative 
    print_comparison("String one", "string one");  // 0
    print_comparison("String two", "string one");  // positive 

   
    print_comparison("", "");      // 0
    print_comparison("", "a");     // negative
    print_comparison("a", "");     // positive

    print_comparison("abc", "abcdef");  // negative
    print_comparison("abcdef", "abc");  // positive

    print_comparison("ABC", "abc");    // 0
    print_comparison("AbCdE", "aBcDe");// 0

    return 0;
}