#include <iostream>
using namespace std;

/*
Known Topics
- Data Types
- Arrays
- Operators
- Variables
- Control Flow
*/

int evenSum(int arr[], int len)
{
    int sum = 0;
    for (int index = 0; index < len; index = index + 1)
    {
        if (arr[index] % 2 == 0)
        {
            sum = sum + arr[index];
        }
    }
    return sum;
}

int parse(string &myString, int &index, char stop)
{
    if (myString[index] == stop)
    {
        return index + 1;
    }
    if (index == myString.length() - 1)
    {
        return -1;
    }
    else if (myString[index] == '(')
    {
        index++;
        index = parse(myString, index, ')');
    }
    else if (myString[index] == '[')
    {
        index++;
        index = parse(myString, index, ']');
    }
    else if (myString[index] == '{')
    {
        index++;
        index = parse(myString, index, '}');
    }
    else
    {
        return false;
    }
}
int main()
{
    int arr[5] = {1, 9, 3, 7, 5};
    cout << evenSum(arr, 5);
}