// R1 fixture: the global namesakes of Spaced.h's scoped types, and one genuine second definition.
struct TSpacedOnly
{
	int b;
};

namespace
{
	struct TAnonOnly
	{
		int b;
	};
}

struct TOtherHost
{
	void Run()
	{
		struct TInline
		{
			static int Thrice(int x) { return x + x + x; }
		};
	}
};

struct TTwice
{
	int b;
};

struct TOtherHost::TNested
{
	int c;
};
