#include "azoth/random/pcg32.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <random>

static_assert(std::uniform_random_bit_generator<azo::pcg32>);
static_assert(azo::pcg32{} == azo::pcg32{ 42, 54 });
static_assert(azo::pcg32{ 1234 } == azo::pcg32{ 1234, 54 });
static_assert((azo::pcg32::min)() == 0u);
static_assert((azo::pcg32::max)() == (std::numeric_limits<std::uint32_t>::max)());
static_assert(azo::pcg32{ 42, 54 }() == 0xa15c02b7u);

TEST(Pcg32, ProducesPublishedReferenceSequence)
{
	azo::pcg32 engine{ 42, 54 };
	EXPECT_EQ(engine(), 0xa15c02b7u);
	EXPECT_EQ(engine(), 0x7b47f409u);
	EXPECT_EQ(engine(), 0xba1d3330u);
	EXPECT_EQ(engine(), 0x83d2f293u);
	EXPECT_EQ(engine(), 0xbfa4784bu);
	EXPECT_EQ(engine(), 0xcbed606eu);
}

TEST(Pcg32, ReseedingRestoresTheStartingPosition)
{
	azo::pcg32 engine{ 42, 54 };
	const auto initial = engine;
	static_cast<void>(engine());
	EXPECT_NE(engine, initial);

	engine.seed(42, 54);
	EXPECT_EQ(engine, initial);

	engine.seed(1234);
	EXPECT_EQ(engine, azo::pcg32{ 1234 });

	engine.seed();
	EXPECT_EQ(engine, azo::pcg32{});
}

TEST(Pcg32, UsesTheLow63BitsOfTheStreamSelector)
{
	azo::pcg32 reference{ 42, 54 };
	azo::pcg32 otherStream{ 42, 55 };
	EXPECT_NE(reference(), otherStream());

	azo::pcg32 sameStream{ 42, (std::uint64_t{ 1 } << 63) | 54u };
	const azo::pcg32 original{ 42, 54 };
	EXPECT_EQ(sameStream, original);
}
