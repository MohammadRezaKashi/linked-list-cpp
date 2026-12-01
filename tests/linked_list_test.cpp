#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

#include "linked_list/linked_list.hpp"

using ll::LinkedList;

namespace {

// Helper: build a list from values, in order
LinkedList make_list(const std::vector<int>& values) {
    LinkedList l;
    for (int v : values) l.push_back(v);
    return l;
}

}  // namespace

// ---------- Construction / size ----------

TEST(LinkedList, StartsEmpty) {
    LinkedList l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
    EXPECT_TRUE(l.to_vector().empty());
}

// ---------- Insertion ----------

TEST(LinkedList, PushBackKeepsOrder) {
    LinkedList l = make_list({1, 2, 3});
    EXPECT_EQ(l.to_vector(), (std::vector<int>{1, 2, 3}));
    EXPECT_EQ(l.size(), 3u);
}

TEST(LinkedList, PushFrontReversesInsertionOrder) {
    LinkedList l;
    l.push_front(1);
    l.push_front(2);
    l.push_front(3);
    EXPECT_EQ(l.to_vector(), (std::vector<int>{3, 2, 1}));
}

TEST(LinkedList, MixedPushFrontAndBack) {
    LinkedList l;
    l.push_back(2);
    l.push_front(1);
    l.push_back(3);
    EXPECT_EQ(l.to_vector(), (std::vector<int>{1, 2, 3}));
}

// ---------- Removal ----------

TEST(LinkedList, PopFrontReturnsAndRemovesHead) {
    LinkedList l = make_list({10, 20});
    EXPECT_EQ(l.pop_front(), 10);
    EXPECT_EQ(l.size(), 1u);
    EXPECT_EQ(l.to_vector(), (std::vector<int>{20}));
}

TEST(LinkedList, PopFrontOnEmptyThrows) {
    LinkedList l;
    EXPECT_THROW(l.pop_front(), std::out_of_range);
}

TEST(LinkedList, PopFrontUntilEmpty) {
    LinkedList l = make_list({1});
    l.pop_front();
    EXPECT_TRUE(l.empty());
    EXPECT_THROW(l.pop_front(), std::out_of_range);
}

TEST(LinkedList, ClearEmptiesList) {
    LinkedList l = make_list({1, 2, 3});
    l.clear();
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
    l.push_back(5);  // still usable after clear
    EXPECT_EQ(l.to_vector(), (std::vector<int>{5}));
}

// ---------- Reverse ----------

TEST(LinkedList, ReverseMultipleElements) {
    LinkedList l = make_list({1, 2, 3, 4});
    l.reverse();
    EXPECT_EQ(l.to_vector(), (std::vector<int>{4, 3, 2, 1}));
    EXPECT_EQ(l.size(), 4u);
}

TEST(LinkedList, ReverseEmptyList) {
    LinkedList l;
    l.reverse();
    EXPECT_TRUE(l.empty());
}

TEST(LinkedList, ReverseSingleElement) {
    LinkedList l = make_list({7});
    l.reverse();
    EXPECT_EQ(l.to_vector(), (std::vector<int>{7}));
}

TEST(LinkedList, ReverseTwiceRestoresOriginal) {
    LinkedList l = make_list({1, 2, 3});
    l.reverse();
    l.reverse();
    EXPECT_EQ(l.to_vector(), (std::vector<int>{1, 2, 3}));
}

TEST(LinkedList, PushBackWorksAfterReverse) {
    LinkedList l = make_list({1, 2, 3});
    l.reverse();
    l.push_back(0);
    EXPECT_EQ(l.to_vector(), (std::vector<int>{3, 2, 1, 0}));
}

// ---------- Print ----------

TEST(LinkedList, PrintFormatsElements) {
    LinkedList l = make_list({1, 2, 3});
    std::ostringstream os;
    l.print(os);
    EXPECT_EQ(os.str(), "1 -> 2 -> 3\n");
}

TEST(LinkedList, PrintSingleElement) {
    LinkedList l = make_list({42});
    std::ostringstream os;
    l.print(os);
    EXPECT_EQ(os.str(), "42\n");
}

TEST(LinkedList, PrintEmptyList) {
    LinkedList l;
    std::ostringstream os;
    l.print(os);
    EXPECT_EQ(os.str(), "\n");
}

// ---------- Move semantics ----------

TEST(LinkedList, MoveConstructorTransfersOwnership) {
    LinkedList a = make_list({1, 2});
    LinkedList b(std::move(a));
    EXPECT_TRUE(a.empty());  // NOLINT: checking moved-from state is intentional
    EXPECT_EQ(b.to_vector(), (std::vector<int>{1, 2}));
}

TEST(LinkedList, MoveAssignmentReplacesContents) {
    LinkedList a = make_list({1, 2});
    LinkedList b = make_list({9, 9, 9});
    b = std::move(a);
    EXPECT_TRUE(a.empty());  // NOLINT
    EXPECT_EQ(b.to_vector(), (std::vector<int>{1, 2}));
}

TEST(LinkedList, SelfMoveAssignmentIsSafe) {
    LinkedList a = make_list({1, 2, 3});
    LinkedList& ref = a;
    a = std::move(ref);
    EXPECT_EQ(a.to_vector(), (std::vector<int>{1, 2, 3}));
}