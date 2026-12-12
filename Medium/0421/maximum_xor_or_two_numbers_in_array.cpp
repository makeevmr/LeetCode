/*
Given an integer array nums, return the maximum result of nums[i] XOR nums[j],
where 0 <= i <= j < n.
Time complexity: O(nums.length * log(max(nums)))
Additional memory complexity: 2^(std::ceil(log(max(nums))) + 1)
*/

#include <vector>
#include <algorithm>
#include <cstdint>
#include <iostream>

class Solution {
public:
  int findMaximumXOR(const std::vector<int>& nums) {
    Trie trie;
    for (const int& val : nums) {
      trie.addNode(static_cast<const std::uint32_t&>(val));
    }
    std::uint32_t answer = 0;
    for (const int& val : nums) {
      answer = std::max(
          answer, trie.findMaxXor(static_cast<const std::uint32_t&>(val)));
    }
    return static_cast<int>(answer);
  }

private:
  class Trie {
  public:
    Trie()
        : root_(new Node()) {};

    void addNode(const std::uint32_t& value) {
      std::uint32_t offset = height_;
      Node* curr_node = root_;
      do {
        --offset;
        if ((value & (1 << offset)) == 0) {
          if (curr_node->zero_ptr == nullptr) {
            curr_node->zero_ptr = new Node();
          }
          curr_node = curr_node->zero_ptr;
        } else {
          if (curr_node->one_ptr == nullptr) {
            curr_node->one_ptr = new Node();
          }
          curr_node = curr_node->one_ptr;
        }
      } while (offset != 0);
    }

    std::uint32_t findMaxXor(const std::uint32_t& value) {
      std::uint32_t answer = 0;
      std::uint32_t offset = height_;
      const Node* curr_node = root_;
      do {
        --offset;
        std::uint32_t power_two = 1 << offset;
        if ((value & power_two) == 0) {
          if (curr_node->one_ptr != nullptr) {
            answer += power_two;
            curr_node = curr_node->one_ptr;
          } else {
            curr_node = curr_node->zero_ptr;
          }
        } else {
          if (curr_node->zero_ptr != nullptr) {
            answer += power_two;
            curr_node = curr_node->zero_ptr;
          } else {
            curr_node = curr_node->one_ptr;
          }
        }
      } while (offset != 0);
      return answer;
    }

  private:
    struct Node {
      Node()
          : zero_ptr(nullptr),
            one_ptr(nullptr) {};

      Node* zero_ptr;
      Node* one_ptr;
    };

    const std::uint32_t height_ = 31;
    Node* root_;
  };
};

int main() {
  Solution sol;
  // const std::vector<int> nums = {3, 10, 5, 25, 2, 8};
  const std::vector<int> nums = {14, 70, 53, 83, 49, 91,
                                 36, 80, 92, 51, 66, 70};
  std::cout << "Answer: " << sol.findMaximumXOR(nums) << '\n';
  return 0;
}
