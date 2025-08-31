#pragma once

#define RUN_TEST(test_func_name) do { \
  int test_result = test_func_name(); \
  if (test_result) return test_result; \
} while (0)
