//Simple cipher encryption/decryption to show off dynamic arrays

#include <iostream>
#include <string>

//Used copilot to generate the alphabet array, which is used in the cipher functions
//(Also used copilot autocomplete to generate most of the above comment. It didn't really know what to do with this line though)
char alphabet[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '.', ',', '!', '?', '\"', '#', ' ', '0'};

//function prototypes
//there's no specific reason as to why some are char[] and some are char*, other then me wanting to show how
//array's are basically specialized pointers
char* GenerateCipher(int offset);
std::string EncryptMessage(std::string message, char cipher[]);
std::string DecryptMessage(std::string message, char cipher[]);
int FindIndex(char target, char* source);

int main()
{
    //get the offset
    int offset = 0;
    std::cout << "What is the offset? ";
    std::cin >> offset;

    //generate the cipher. This must be a dynamic array
    char* cipher = GenerateCipher(offset);   

    //using a hard coded string for simplicity's sake
    std::string rep = "Cat Dad because cat and dad are easy to see if they were done correctly";
    std::cout << "Encrpting " << std::endl << rep << std::endl;

    //encrypt the message
    rep = EncryptMessage(rep, cipher);
    std::cout << rep << std::endl;

    std::cout << std::endl;

    std::cout << "Decrypting " << std::endl << rep << std::endl;
    
    //decrypt the message
    rep = DecryptMessage(rep, cipher);
    std::cout << rep << std::endl;

    //CRITICAL!!!!!
    //Any time you assign memory, you MUST free it!
    free(cipher);
}

char* GenerateCipher(int offset)
{
    char* cipher = NULL;

    int arraySize = 0;
    int index = 0;
    char current = ' ';
    current = alphabet[index];

    //using 0 as a kind of null terminator, marking the end of the alphabet array.
    //this lets us find the length regardless of how many non-letter characters are in it
    //remember, c++ does not have a length function for arrays!
    while (current != '0')
    {
        index += 1;
        current = alphabet[index];
    }
    arraySize = index + 1;
    
    //malloc assigns a number of bytes. sizeof(char) tells us how many bytes each element needs
    cipher = (char*) malloc(sizeof(char) * arraySize);

    //first 26 are the shifted letters
    for (int i = 0; i < 26; i++)
    {
        int targetIndex = (i + offset) % 26; //ensures things wrap around. Z becomes A, ect.
        cipher[i] = alphabet[targetIndex];   //I am unsure why on my computer Visual Studio warns me on this line.
    }

    //remaining are non-letters that don't get shifted
    for (int i = 26; i < arraySize; i++)
    {
        cipher[i] = alphabet[i];
    }

    return cipher;
}

std::string EncryptMessage(std::string message, char cipher[])
{
    //copying the string so we have a string of the appropiate length
    std::string result = message;
    
    for (int i = 0; i < result.length(); i++)
    {
        int index = FindIndex(message[i], alphabet);
        if (index < 0) result[i] = '#'; //failsafe, replace unknown character with #
        else result[i] = cipher[index];
    }

    return result;
}

std::string DecryptMessage(std::string message, char cipher[])
{
    //copying the string so we have a string of the appropiate length
    std::string result = message;

    for (int i = 0; i < result.length(); i++)
    {
        int index = FindIndex(message[i], cipher);
        result[i] = alphabet[index];
    }

    return result;
}

//there is no default find in C++ for searching the contents of an array
//this is also why we need the 0 as the terminator in the array, it's the only way we can safely
//navigate the array
int FindIndex(char target, char* source)
{
    int result = 0;
    target = toupper(target);
    
    while (source[result] != '0')
    {
        if (source[result] == target) break;
        result += 1;
    }

    //this does assume that we are never using 0 as an actual character in the encryption
    if (source[result] == '0') result = -1;

    return result;
}
