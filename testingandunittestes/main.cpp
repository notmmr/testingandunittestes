#include <iostream>

#include "extended_array.h"

int main() 
{
    try 
    {
        ExtArray<int> arr = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        std::cout << "mean entire array: " << arr.mean() << std::endl;
        std::cout << "mea range (2,7): " << arr.mean(2, 7) << std::endl;

        ExtArray<bool> barr = { true, false, true, false, true };
        std::cout << "bool array: " << barr.check_sum() << std::endl;

        ExtArray<int> biarr = { 1, 0, 1, 1, 0 };
        std::cout << "bit array: " << biarr.check_sum() << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}