#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "algos.hpp"
#include <string>

TEST_CASE("removeDuplicates with mix of characters")
{
    std::string in = "abbaca";
    std::string out = removeDuplicates(in);
    REQUIRE(out == "ca");
}

TEST_CASE("removeDuplicates with mix that will all be removed")
{
    std::string in = "abccba";
    std::string out = removeDuplicates(in);
    REQUIRE(out == "");
}

TEST_CASE("removeDuplicates with all same - even")
{
    std::string in = "aaaa";
    std::string out = removeDuplicates(in);
    REQUIRE(out == "");
}

TEST_CASE("removeDuplicates with all same - odd")
{
    std::string in = "aaa";
    std::string out = removeDuplicates(in);
    REQUIRE(out == "a");
}

TEST_CASE("removeDup;licates with empty input")
{
    std::string in = "";
    std::string out = removeDuplicates(in);
    REQUIRE(out == "");
}

TEST_CASE("clean_backspace_string with one backspace")
{
    std::string in = "ab<c";
    std::string out = clean_backspace_string(in);
    REQUIRE(out == "ac");
}

TEST_CASE("clean_backspace leaves no characters")
{
    std::string in = "abc<<<";
    std::string out = clean_backspace_string(in);
    REQUIRE(out == "");
}

TEST_CASE("clean_backspace with more < than other characters")
{
    std::string in = "a<<b<<";
    std::string out = clean_backspace_string(in);
    REQUIRE(out == "");
}

TEST_CASE("clean_backspace with only a <")
{
    std::string in = "<";
    std::string out = clean_backspace_string(in);
    REQUIRE(out == "");
}

TEST_CASE("stack_contains_restore with multiple elements")
{
    std::stack<int> S;
    std::queue<int> Q;
    for (int i = 1; i < 6; i++)
    {
        S.push(i);
    }
    bool test1 = stack_contains_restore(S, Q, 1);
    REQUIRE(test1 == true);

    bool test3 = stack_contains_restore(S, Q, 3);
    REQUIRE(test3 == true);

    bool test5 = stack_contains_restore(S, Q, 5);
    REQUIRE (test5 == true);

    bool test6 = stack_contains_restore(S, Q, 6);
    REQUIRE(test6 == false);

    REQUIRE(Q.empty());
    REQUIRE(S.size() == 5);
    for (int i = 5; i > 0; i--)
    {
        REQUIRE(S.top() == i);
        S.pop();
    }
}

TEST_CASE("stack_contains_restore with one element in stack")
{
    std::stack<int> S;
    std::queue<int> Q;

    S.push(1);
    bool test1 = stack_contains_restore(S, Q, 1);
    REQUIRE(test1 == true);

    bool test2 = stack_contains_restore(S, Q, 2);
    REQUIRE(test2 == false);

    REQUIRE(Q.empty());
    REQUIRE(S.top() == 1);
    REQUIRE(S.size() == 1);
}

TEST_CASE("stack_contains_restore with no elements in the stack")
{
    std::stack<int> S;
    std::queue<int> Q;
    bool testEmpty = stack_contains_restore(S, Q, 1);
    REQUIRE(testEmpty == false);
}

TEST_CASE("stack_contains_restore with non empty queue")
{
    std::stack<int> S;
    std::queue<int> Q;
    S.push(1);
    Q.push(1);

    REQUIRE_THROWS_AS(stack_contains_restore(S, Q, 1), std::invalid_argument);
}