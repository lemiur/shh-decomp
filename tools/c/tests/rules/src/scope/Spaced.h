// R1 fixture: types that share a name but not a scope.
namespace xml
{
	struct TSpacedOnly
	{
		int a;
	};
}

namespace
{
	struct TAnonOnly
	{
		int a;
	};
}

struct THost
{
	void Run()
	{
		struct TInline
		{
			static int Twice(int x) { return x + x; }
		};
	}
};

struct TTwice
{
	int a;
};
