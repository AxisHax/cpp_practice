#include <iostream>

#pragma region IntArray RAII wrapper
/// <summary>
/// Represents a dynamic array of integers with move semantics and disabled copy operations.
/// </summary>
class IntArray
{
public:
	/// <summary>
	/// Constructs an IntArray with a specified number of elements.
	/// </summary>
	/// <param name="n">The number of elements in the array.</param>
	explicit IntArray(int n);

	/// <summary>
	/// Constructs an IntArray object from a raw array of integers.
	/// </summary>
	/// <param name="array">Pointer to the first element of the integer array.</param>
	/// <param name="n">The number of elements in the array.</param>
	explicit IntArray(int* array, int n);

	/// <summary>
	/// Destroys the IntArray object and releases any resources it holds.
	/// </summary>
	~IntArray();

	/// <summary>
	/// Provides access to the element at the specified index.
	/// </summary>
	/// <param name="i">The index of the element to access.</param>
	/// <returns>A reference to the element at the given index.</returns>
	int& operator[](int i);

	/// <summary>
	/// Returns the number of elements contained in the object.
	/// </summary>
	/// <returns>The number of elements as an integer.</returns>
	int size() const noexcept;

	IntArray(const IntArray&) = delete; // Disallow copy for now.

	IntArray& operator=(const IntArray&) = delete; // Disallow copy.

	/// <summary>
	/// Move constructor for the IntArray class.
	/// </summary>
	/// <param name="">An rvalue reference to another IntArray object to move from.</param>
	IntArray(IntArray&&) noexcept; // Move allowed.

	/// <summary>
	/// Move assignment operator for the IntArray class.
	/// </summary>
	/// <param name="">Rvalue reference to another IntArray whose contents will be moved.</param>
	/// <returns>Returns a reference to the assigned IntArray object.</returns>
	IntArray& operator=(IntArray&&) noexcept; // Move allowed.

private:
	/// <summary>
	/// Pointer to an array of integers.
	/// </summary>
	int* data_;

	/// <summary>
	/// An integer variable named n_.
	/// </summary>
	int n_;
};

IntArray::IntArray(int n)
{
	n_ = (n > 0) ? n : 0;

	if (n_ > 0)
	{
		data_ = new int[n_]();
	}
	else
	{
		data_ = nullptr;
	}
}

IntArray::IntArray(int* array, int n)
{
	if (array)
	{
		n_ = (n > 0) ? n : 0;

		if (n > 0)
		{
			data_ = new int[n_]();

			for (int i = 0; i < n_; i++)
			{
				data_[i] = array[i];
			}
		}
		else
		{
			data_ = nullptr;
		}
	}
	else
	{
		// If the array is null just initialize the data to null.
		data_ = nullptr;
		n_ = 0;
	}
}

IntArray::~IntArray()
{
	// Release resources.
	delete[] data_;
	n_ = 0;
}

int& IntArray::operator[](int i)
{
	// Return the element at the provided index.
	return data_[i];
}

int IntArray::size() const noexcept
{
	// Return the size of the data.
	return n_;
}

IntArray::IntArray(IntArray&& other) noexcept
	: data_(other.data_), n_(other.n_) // This assigns the instance data to the source data
{
	// Release data pointer from source object so its 
	// destructor doesn't free memory multiple times.
	other.data_ = nullptr;
	other.n_ = 0;
}

IntArray& IntArray::operator=(IntArray&& other) noexcept
{
	if (this != &other)
	{
		// Delete the existing array.
		delete[] data_;

		// Move data and its length from 
		// source object to current object.
		data_ = other.data_;
		n_ = other.n_;

		// Release data pointer from source object so its 
		// destructor doesn't free memory multiple times.
		other.data_ = nullptr;
		other.n_ = 0;
	}

	// If it's the same object just return it.
	return *this;
}

#pragma endregion

static void Ex3_1()
{
	int temp = 99;
	int& refTemp = temp;

	std::cout << "\ttemp = " << temp << ".\n";

	refTemp++;

	std::cout << "\ttemp = " << temp << ".\n";
}

static void Ex3_2()
{
	int temp = 101;
	int* p = &temp;

	std::cout << "\ttemp = " << temp << ".\n";

	*p -= 100;

	std::cout << "\ttemp = " << temp << ".\n";
}

static void DoubleValue(int& value)
{
	value *= 2.0;
}

static void DoubleValue(int* value)
{
	if (!value)
	{
		return;
	}

	*value *= 2.0;
}

/// <summary>
/// Sort an array of integers using selection sort.
/// </summary>
/// <param name="array">The array to sort.</param>
/// <param name="size">The size of the array.</param>
static void SelectionSort(int* array, int size)
{
	// Validate the array.
	if (!array || size <= 1)
	{
		return;
	}

	// Implement insersion sort.
	for (int i = 0; i < size; i++)
	{
		int smallestNum = i;

		for (int j = i + 1; j < size; j++)
		{
			if (array[j] < array[smallestNum])
			{
				// Update min.
				smallestNum = j;
			}
		}

		int temp = array[i];
		array[i] = array[smallestNum];
		array[smallestNum] = temp;

	}
}

/// <summary>
/// Allocates a new integer on the heap and initializes it with the specified value.
/// </summary>
/// <param name="value">The integer value to initialize the allocated memory with.</param>
/// <returns>A pointer to the newly allocated integer containing the specified value.</returns>
static int* MakeInt(int value)
{
	return new int(value);
}

/// <summary>
/// Return a copy of an array of size n.
/// </summary>
/// <param name="src">The source array.</param>
/// <param name="n">The size of the source array.</param>
/// <returns>A new array of size n that's a clone of src.</returns>
static int* CloneArray(const int* src, int n)
{
	// Return a allocated copy of an array of size n.

	// Handle special cases.
	if (!src)
	{
		return nullptr;
	}
	else if (n == 0)
	{
		return new int[0];
	}

	int* clonedArray = new int[n];

	for (int i = 0; i < n; i++)
	{
		clonedArray[i] = src[i];
	}

	return clonedArray;
}

/// <summary>
/// Fill a range of elements in an array with the given value.
/// </summary>
/// <param name="begin">Pointer to the first element.</param>
/// <param name="end">Pointer to the end of the range. Data will be written to the array from (begin) to (end - 1).</param>
/// <param name="value">The value to write.</param>
static void FillRange(int* begin, int* end, int value)
{
	if ((!begin || !end) || begin > end)
	{
		return;
	}

	for (int* it = begin; it < end; ++it)
	{
		*it = value;
	}
}

/// <summary>
/// Print the contents of an array.
/// </summary>
/// <param name="arr">The array to print.</param>
/// <param name="size">The size of the array.</param>
static void PrintArray(const int* arr, int size)
{
	if (!arr || size < 1)
	{
		return;
	}

	for (int i = 0; i < size; i++)
	{
		if (i == size - 1)
		{
			std::cout << arr[i] << ".\n";
			break;
		}

		std::cout << arr[i] << ", ";
	}
}

/// <summary>
/// Prints the elements of an IntArray to the standard output, separated by commas, ending with a period.
/// </summary>
/// <param name="data">The IntArray to be printed.</param>
static void PrintArray(IntArray &data)
{
	int count = data.size();

	if (count < 1)
	{
		return;
	}

	for (int i = 0; i < count; i++)
	{
		if (i == count - 1)
		{
			std::cout << data[i] << ".\n";
			break;
		}

		std::cout << data[i] << ", ";
	}
}

/// <summary>
/// Test out C++ concepts.
/// </summary>
/// <returns>0 on a successful run, non-zero if there was an error.</returns>
int main()
{
#pragma region References Notes

	/** Refrences
	*		1. Must be initialized when declared.
	*		2. Cannot be reseated.
	*		3. Cannot be null.
	*		4. Syntactically act like the object they alias.
	*/

#pragma endregion

	int x = 42;
	int& ref = x; // This should now point to x.

	std::cout << ">>> main(): \n\ttest value x = " << x << ".\n\ttest value ref = " << ref << ".\n";

	ref = 12;

	std::cout << "\ttest value x is now " << x << ".\n";

#pragma region Pointers Notes
	/** Pointers
	*		1. Can be reseated to point to something else.
	*		2. Can be null (nullptr).
	*		3. Explicitly dereferenced with *. Ex: *somePtrVar
	*/
#pragma endregion

	int y = 42; 
	int* py = &y; // Points to y (we give it the memory address of y).
	*py = 10; // Modifies value of y.
	py = nullptr; // Pointer now points to nothing.

#pragma region Dynamic Memory Notes
	/* Const and what it does.

	int* q; // Pointer to a modifiable int.
	const int* q; // Pointer to an int that you can't modify, but the pointer itself can be reseated.
	int* const* q; // A constant pointer. Cannot reseat the pointer but the value it's pointing to can be modified.
	const int* const* q; // Const pointer to const int. Both the pointer and the value being pointed to cannot be modified.

	*/

	/*
	int testNum = 2; // Dummy int variable.
	const int* q = new int(50);
	*q += 1; // Error C3892: Can't assign to a variable that's const.
	q = &testNum; // No error since we can reseat it.

	int* const r = new int(51);
	*r += 1; // Valid. Data being pointed to is modifiable.
	r = &testNum; // Error C3892 again.

	const int* const s = new int(52);

	// Error C3892 again. s both cannot be reseated because the pointer is const, and the data being pointed to is also const.
	*s += 1;
	s = &testNum;

	*/
#pragma endregion

	Ex3_1();
	Ex3_2();

	int val1 = 50;
	int* pval1 = new int(50);

	std::cout << "\ttest value val1 = " << val1 << " & test value pval1 = " << *pval1 << ".\n";

	DoubleValue(val1);
	DoubleValue(pval1);

	std::cout << "\t<<< DoubleValue(): test value val1 = " << val1 << " & test value pval1 = " << *pval1 << ".\n";

	int arrSize = 10;
	int* numArr = new int[arrSize] { 4, 9, 2, 15, 1, 32, 11, 0, 7, 2 };

	std::cout << "\ttest array values: \n\t\t";

	PrintArray(numArr, arrSize);

	SelectionSort(numArr, arrSize);

	std::cout << "\tsorted array values: \n\t\t";

	PrintArray(numArr, arrSize);

	// Exercise for 3.2:

	int* pval2 = MakeInt(75);

	std::cout << "\t<<< MakeInt() return value: " << *pval2 << ".\n"; // Shows *pval2 = 75.

	delete pval2;

	int* arrCopy = CloneArray(numArr, arrSize);

	std::cout << "\t<<< CloneArray() return values: \n\t\t";

	PrintArray(arrCopy, arrSize);
	FillRange(arrCopy, arrCopy + arrSize, 5);

	std::cout << "\t<<< FillRange() values: \n\t\t";

	PrintArray(arrCopy, arrSize);

	IntArray raiiWrapper = IntArray(arrCopy, arrSize);

	std::cout << "\t test IntArray data allocation: \n\t\t";

	PrintArray(raiiWrapper);

	// Free allocated memory.
	delete[] arrCopy;
	delete py;
	delete pval1;
	delete[] numArr;

	return 0;
}