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
}