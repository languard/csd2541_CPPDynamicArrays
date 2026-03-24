
//Basic demonstration of dynamic arrays

#include <iostream>

int main()
{
    int arraySize = 0;
    int* arrayOne = NULL;
    int* arrayTwo = NULL;

    std::cout << "How many numbers? ";
    std::cin >> arraySize;

    //old fasion way
    arrayOne = (int*) malloc(sizeof(int) * arraySize);
    //more modern way
    arrayTwo = new int[arraySize];

    //arrays are filled with junk potentially which is why you *always* set the initial values
    for (int i = 0; i < arraySize; i++)
    {
        std::cout << i << " ofw: " << arrayOne[i] << std::endl;
        std::cout << i << " mmw: " << arrayTwo[i] << std::endl;
        arrayOne[i] = 0;
        arrayTwo[i] = 0;
    }

    //if you assign memory, you ***MUST*** release it! 
    // You should also set the released pointers to NULL, but that is not required. Strongly encouraged though.
    
    //old fasion way
    free(arrayOne);
    //more modern way
    delete(arrayTwo);

    //DO NOT MIX METHODS!
    //use malloc/free or new/delete. Do not mix them!
}

