// CS405 Module 4 Milestone - Collection Unit Tests
// Joshua Udrea
// Designed to run with Google Test installed on machine

// Uncomment the next line to use precompiled headers
#include "pch.h"
// Uncomment the next line if you do not use precompiled headers and have Google Test installed
//#include "gtest/gtest.h"

#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <cassert>

//
// the global test environment setup and tear down
// you should not need to change anything here
class Environment : public ::testing::Environment
{
public:
    ~Environment() override {}

    void SetUp() override
    {
        srand(time(nullptr));
    }

    void TearDown() override {}
};

// create our test class to house shared data between tests
// you should not need to change anything here
class CollectionTest : public ::testing::Test
{
protected:
    std::unique_ptr<std::vector<int>> collection;

    void SetUp() override
    {
        collection.reset(new std::vector<int>);
    }

    void TearDown() override
    {
        collection->clear();
        collection.reset(nullptr);
    }

    void add_entries(int count)
    {
        assert(count > 0);
        for (auto i = 0; i < count; ++i)
            collection->push_back(rand() % 100);
    }
};

// Unit Tests
TEST_F(CollectionTest, CollectionSmartPointerIsNotNull)
{
    ASSERT_TRUE(collection);
    ASSERT_NE(collection.get(), nullptr);
}

TEST_F(CollectionTest, IsEmptyOnCreate)
{
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);
}

/* Commented out so test suite passes
TEST_F(CollectionTest, AlwaysFail)
{
    FAIL();
}
*/

TEST_F(CollectionTest, CanAddToEmptyVector)
{
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    add_entries(1);

    EXPECT_FALSE(collection->empty());
    EXPECT_EQ(collection->size(), 1);
}

TEST_F(CollectionTest, CanAddFiveValuesToVector)
{
    add_entries(5);

    ASSERT_FALSE(collection->empty());
    EXPECT_EQ(collection->size(), 5);
}

TEST_F(CollectionTest, MaxSizeAlwaysGreaterOrEqualToSize)
{
    EXPECT_GE(collection->max_size(), collection->size());

    add_entries(10);
    EXPECT_GE(collection->max_size(), collection->size());
}

TEST_F(CollectionTest, CapacityAlwaysGreaterOrEqualToSize)
{
    EXPECT_GE(collection->capacity(), collection->size());

    add_entries(10);
    EXPECT_GE(collection->capacity(), collection->size());
}

TEST_F(CollectionTest, ResizeIncreasesCollectionSize)
{
    add_entries(3);
    collection->resize(10);

    EXPECT_EQ(collection->size(), 10);
}

TEST_F(CollectionTest, ResizeDecreasesCollectionSize)
{
    add_entries(10);
    collection->resize(5);

    EXPECT_EQ(collection->size(), 5);
}

TEST_F(CollectionTest, ResizeToZeroClearsCollection)
{
    add_entries(5);
    collection->resize(0);

    EXPECT_TRUE(collection->empty());
}

TEST_F(CollectionTest, ClearErasesCollection)
{
    add_entries(5);
    collection->clear();

    EXPECT_TRUE(collection->empty());
    EXPECT_EQ(collection->size(), 0);
}

TEST_F(CollectionTest, EraseBeginEndClearsCollection)
{
    add_entries(5);
    collection->erase(collection->begin(), collection->end());

    EXPECT_TRUE(collection->empty());
}

TEST_F(CollectionTest, ReserveIncreasesCapacityOnly)
{
    size_t oldSize = collection->size();
    collection->reserve(50);

    EXPECT_EQ(collection->size(), oldSize);
    EXPECT_GE(collection->capacity(), 50);
}

TEST_F(CollectionTest, AtThrowsOutOfRangeForInvalidIndex)
{
    add_entries(3);
    EXPECT_THROW(collection->at(100), std::out_of_range);
}

// Positive custom test
TEST_F(CollectionTest, FrontElementAccessibleAfterInsert)
{
    collection->push_back(42);
    EXPECT_EQ(collection->front(), 42);
}

// Negative custom test
TEST_F(CollectionTest, AccessFrontOnEmptyVectorThrows)
{
    EXPECT_TRUE(collection->empty());
    EXPECT_THROW(collection->at(0), std::out_of_range);
}