// Unit tests for input validation (no database needed)
#include <string>

#include "TestFramework.hpp"
#include "Validator.hpp"

using namespace validation;

TEST(parseId_accepts_positive_number) {
    CHECK_EQ(parseId("1001"), 1001);
    CHECK_EQ(parseId(" 42 "), 42);
}

TEST(parseId_rejects_text) {
    CHECK_THROWS(parseId("abc"), ValidationError);
    CHECK_THROWS(parseId("12a"), ValidationError);
}

TEST(parseId_rejects_zero_negative_and_too_large) {
    CHECK_THROWS(parseId("0"), ValidationError);
    CHECK_THROWS(parseId("-5"), ValidationError);
    CHECK_THROWS(parseId("12345678901"), ValidationError);
}

TEST(validateName_trims_and_accepts_turkish_letters) {
    CHECK_EQ(validateName("  Ayşe ", "name"), std::string("Ayşe"));
    CHECK_EQ(validateName("O'Neil-Smith", "surname"), std::string("O'Neil-Smith"));
}

TEST(validateName_rejects_digits_and_symbols) {
    CHECK_THROWS(validateName("Ali3", "name"), ValidationError);
    CHECK_THROWS(validateName("Ali_", "name"), ValidationError);
}

TEST(validateName_rejects_empty_and_too_long) {
    CHECK_THROWS(validateName("   ", "name"), ValidationError);
    CHECK_THROWS(validateName(std::string(101, 'a'), "name"), ValidationError);
}

TEST(validateDepartment_converts_to_upper_case) {
    CHECK_EQ(validateDepartment("ceng"), std::string("CENG"));
    CHECK_EQ(validateDepartment("Cse"), std::string("CSE"));
}

TEST(validateDepartment_rejects_bad_length_and_symbols) {
    CHECK_THROWS(validateDepartment("C"), ValidationError);
    CHECK_THROWS(validateDepartment("C-E"), ValidationError);
    CHECK_THROWS(validateDepartment("ABCDEFGHIJK"), ValidationError);
}

TEST(validateEmail_accepts_and_lowercases_valid_address) {
    CHECK_EQ(validateEmail("Ali@School.EDU"), std::string("ali@school.edu"));
    CHECK_EQ(validateEmail("sude.bali@stu.fbu.edu.tr"), std::string("sude.bali@stu.fbu.edu.tr"));
}

TEST(validateEmail_rejects_invalid_addresses) {
    CHECK_THROWS(validateEmail("ali@"), ValidationError);
    CHECK_THROWS(validateEmail("ali.school.edu"), ValidationError);
    CHECK_THROWS(validateEmail("a@b.c"), ValidationError);
    CHECK_THROWS(validateEmail("ali @school.edu"), ValidationError);
}

int main() {
    return runAllTests();
}
