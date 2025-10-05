#include <cstdio>
#include <utility>

class FileHandle
{
public:
	FileHandle(const char* path, const char* mode)
		: f_(std::fopen(path, mode))
	{ }

	~FileHandle()
	{
		if (f_)
		{
			std::fclose(f_);
		}
	}

	FileHandle(const FileHandle&) = delete;

	FileHandle& operator=(const FileHandle&) = delete;

	FileHandle(FileHandle&& other) noexcept
		: f_(other.f_)
	{
		other.f_ = nullptr;
	}

	FileHandle& operator=(FileHandle&& other) noexcept
	{
		if (this != &other)
		{
			if (f_)
			{
				std::fclose(f_);
			}

			f_ = other.f_;
			other.f_ = nullptr;
		}

		return *this;
	}

	std::FILE* Get() const noexcept
	{
		return f_;
	}

	explicit operator bool() const noexcept
	{
		return f_ != nullptr;
	}
private:
	std::FILE* f_ = nullptr;
};