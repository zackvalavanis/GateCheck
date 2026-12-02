#include <cmath>
#include <ctime>
#include <fstream>
#include <gtest/gtest.h>
#include <iostream>
#include <math.h>
#include <string>

#define private public
#include "../code/interval_tree.h"
#include "../code/priority_queue.h"

class test_IntervalTree : public ::testing::Test
{
protected:
  Interval_Tree tree;
};

TEST_F(test_IntervalTree, NewNodeSetsFields)
{
  Node *n = tree.New_Node(1, 2, "ORD", "AA123", "B12");

  EXPECT_EQ(n->i.low, 1);
  EXPECT_EQ(n->i.high, 2);
  EXPECT_EQ(n->i.airport, "ORD");
  EXPECT_EQ(n->i.flight, "AA123");
  EXPECT_EQ(n->i.gate_id, "B12");

  delete n;
}

TEST_F(test_IntervalTree, InsertIntoEmptyTree)
{
  tree.Insert_Interval(1, 2, "ORD", "AA123", "B12");

  Node *root = tree.Get_Root();
  ASSERT_NE(root, nullptr);

  EXPECT_EQ(root->i.low, 1);
  EXPECT_EQ(root->i.high, 2);
  EXPECT_EQ(root->i.airport, "ORD");
  EXPECT_EQ(root->i.flight, "AA123");
  EXPECT_EQ(root->i.gate_id, "B12");
  EXPECT_EQ(root->max, 2);
}

TEST_F(test_IntervalTree, SmallerGoesLeft)
{
  tree.Insert_Interval(5, 6, "ORD", "AA555", "B12");
  tree.Insert_Interval(1, 2, "ORD", "AA123", "B12");

  Node *root = tree.Get_Root();
  ASSERT_NE(root, nullptr);
  ASSERT_NE(root->left, nullptr);

  EXPECT_EQ(root->max, 6);
  EXPECT_EQ(root->left->i.low, 1);
  EXPECT_EQ(root->left->i.high, 2);
  EXPECT_EQ(root->left->i.airport, "ORD");
  EXPECT_EQ(root->left->i.flight, "AA123");
  EXPECT_EQ(root->left->i.gate_id, "B12");
  EXPECT_EQ(root->left->max, 2);
}

TEST_F(test_IntervalTree, EqualOrLargerGoesRight)
{
  tree.Insert_Interval(3, 6, "ORD", "AA555", "B12");
  tree.Insert_Interval(5, 6, "ORD", "AA444", "B12");
  tree.Insert_Interval(5, 6, "ORD", "AA888", "B12");
  tree.Insert_Interval(1, 2, "ORD", "AA333", "B12");

  Node *root = tree.Get_Root();
  ASSERT_NE(root, nullptr);
  ASSERT_NE(root->left, nullptr);
  ASSERT_NE(root->right, nullptr);
  ASSERT_NE(root->right->right, nullptr);

  EXPECT_EQ(root->max, 6);
  EXPECT_EQ(root->left->i.low, 1);
  EXPECT_EQ(root->left->i.high, 2);
  EXPECT_EQ(root->left->i.airport, "ORD");
  EXPECT_EQ(root->left->i.flight, "AA333");
  EXPECT_EQ(root->left->i.gate_id, "B12");
  EXPECT_EQ(root->left->max, 2);

  EXPECT_EQ(root->right->i.low, 5);
  EXPECT_EQ(root->right->i.high, 6);
  EXPECT_EQ(root->right->i.airport, "ORD");
  EXPECT_EQ(root->right->i.flight, "AA444");
  EXPECT_EQ(root->right->i.gate_id, "B12");
  EXPECT_EQ(root->right->max, 6);

  EXPECT_EQ(root->right->right->i.low, 5);
  EXPECT_EQ(root->right->right->i.high, 6);
  EXPECT_EQ(root->right->right->i.airport, "ORD");
  EXPECT_EQ(root->right->right->i.flight, "AA888");
  EXPECT_EQ(root->right->right->i.gate_id, "B12");
  EXPECT_EQ(root->right->right->max, 6);
}

TEST_F(test_IntervalTree, MaxUpdatesWithLargerHigh)
{
  tree.Insert_Interval(3, 6, "ORD", "AA555", "B12");
  tree.Insert_Interval(5, 7, "ORD", "AA444", "B12");
  tree.Insert_Interval(5, 10, "ORD", "AA888", "B12");
  tree.Insert_Interval(1, 2, "ORD", "AA333", "B12");

  Node *root = tree.Get_Root();
  ASSERT_NE(root, nullptr);
  ASSERT_NE(root->left, nullptr);
  ASSERT_NE(root->right, nullptr);
  ASSERT_NE(root->right->right, nullptr);

  EXPECT_EQ(root->max, 10);
  EXPECT_EQ(root->left->max, 2);
  EXPECT_EQ(root->right->max, 10);
  EXPECT_EQ(root->right->right->max, 10);
}

TEST_F(test_IntervalTree, FindConflictsOnEmptyTree)
{
  std::vector<Interval> result = tree.Find_Conflicts(3, 6, "ORD", "AA555", "B12");

  EXPECT_EQ(result.size(), 0);
}

TEST_F(test_IntervalTree, BackToBackFlightsDontConflict)
{
  tree.Insert_Interval(3, 6, "ORD", "AA555", "B12");
  std::vector<Interval> result = tree.Find_Conflicts(6, 7, "ORD", "AA444", "B12");

  EXPECT_EQ(result.size(), 0);
}

TEST_F(test_IntervalTree, OverlappingFligthsSameGateConflict)
{
  tree.Insert_Interval(3, 6, "ORD", "AA555", "B12");
  std::vector<Interval> result = tree.Find_Conflicts(4, 5, "ORD", "AA444", "B12");

  EXPECT_EQ(result.size(), 1);
}

TEST_F(test_IntervalTree, OverlappingTimesDifferentGatesNoConflict)
{
  tree.Insert_Interval(3, 6, "ORD", "AA555", "B12");
  std::vector<Interval> result = tree.Find_Conflicts(4, 5, "ORD", "AA444", "C1");

  EXPECT_EQ(result.size(), 0);
}

TEST_F(test_IntervalTree, AllIntervalsComeBackSorted)
{
  tree.Insert_Interval(3, 6, "ORD", "AA555", "B12");
  tree.Insert_Interval(5, 7, "ORD", "AA444", "B12");
  tree.Insert_Interval(5, 10, "ORD", "AA888", "B12");
  tree.Insert_Interval(1, 2, "ORD", "AA333", "B12");

  std::vector<Interval> results = tree.All_Intervals();

  ASSERT_EQ(results.size(), 4);
  EXPECT_EQ(results[0].low, 1);
  EXPECT_EQ(results[1].low, 3);
  EXPECT_EQ(results[2].low, 5);
  EXPECT_EQ(results[3].low, 5);
  EXPECT_EQ(results[3].high, 10);
}
