#include <gtest/gtest.h>

#include <array>
#include <cstdint>

#include "ringbuf/ringbuf.h"

namespace {

constexpr std::size_t kCapacity = 4U;

class RingBufTest : public ::testing::Test {
protected:
    void SetUp() override { ASSERT_EQ(ringbuf_init(&rb_, storage_.data(), storage_.size()), RINGBUF_OK); }

    std::array<std::uint8_t, kCapacity> storage_{};
    ringbuf_t rb_{};
};

TEST_F(RingBufTest, ReqRb001StartsEmpty)
{
    EXPECT_TRUE(ringbuf_is_empty(&rb_));
    EXPECT_FALSE(ringbuf_is_full(&rb_));
    EXPECT_EQ(ringbuf_count(&rb_), 0U);
}

TEST_F(RingBufTest, ReqRb002PreservesFifoOrder)
{
    for (std::uint8_t v : {10, 20, 30}) {
        ASSERT_EQ(ringbuf_push(&rb_, v), RINGBUF_OK);
    }
    std::uint8_t out = 0U;
    for (std::uint8_t expected : {10, 20, 30}) {
        ASSERT_EQ(ringbuf_pop(&rb_, &out), RINGBUF_OK);
        EXPECT_EQ(out, expected);
    }
    EXPECT_TRUE(ringbuf_is_empty(&rb_));
}

TEST_F(RingBufTest, ReqRb003RejectsPushWhenFullWithoutOverwriting)
{
    for (std::uint8_t v = 1U; v <= kCapacity; ++v) {
        ASSERT_EQ(ringbuf_push(&rb_, v), RINGBUF_OK);
    }
    EXPECT_TRUE(ringbuf_is_full(&rb_));
    EXPECT_EQ(ringbuf_push(&rb_, 99U), RINGBUF_ERR_FULL);

    std::uint8_t out = 0U;
    ASSERT_EQ(ringbuf_peek(&rb_, &out), RINGBUF_OK);
    EXPECT_EQ(out, 2U) << "oldest element must survive a rejected push";
}

TEST_F(RingBufTest, ReqRb004WrapsAroundTheEndOfStorage)
{
    std::uint8_t out = 0U;
    // Advance head/tail past the end several times.
    for (std::uint8_t round = 0U; round < 3U * kCapacity; ++round) {
        ASSERT_EQ(ringbuf_push(&rb_, round), RINGBUF_OK);
        ASSERT_EQ(ringbuf_pop(&rb_, &out), RINGBUF_OK);
        EXPECT_EQ(out, round);
    }
    EXPECT_TRUE(ringbuf_is_empty(&rb_));
}

TEST_F(RingBufTest, ReqRb005PopAndPeekOnEmptyReportError)
{
    std::uint8_t out = 0xAAU;
    EXPECT_EQ(ringbuf_pop(&rb_, &out), RINGBUF_ERR_EMPTY);
    EXPECT_EQ(ringbuf_peek(&rb_, &out), RINGBUF_ERR_EMPTY);
    EXPECT_EQ(out, 0xAAU) << "output must be untouched on error";
}

TEST_F(RingBufTest, ReqRb006ResetDiscardsContent)
{
    ASSERT_EQ(ringbuf_push(&rb_, 1U), RINGBUF_OK);
    ringbuf_reset(&rb_);
    EXPECT_TRUE(ringbuf_is_empty(&rb_));
}

TEST(RingBufArgs, ReqRb007RejectsInvalidArguments)
{
    ringbuf_t rb{};
    std::uint8_t storage[2] = {0U, 0U};
    std::uint8_t out = 0U;
    EXPECT_EQ(ringbuf_init(nullptr, storage, 2U), RINGBUF_ERR_NULL);
    EXPECT_EQ(ringbuf_init(&rb, nullptr, 2U), RINGBUF_ERR_NULL);
    EXPECT_EQ(ringbuf_init(&rb, storage, 0U), RINGBUF_ERR_SIZE);
    EXPECT_EQ(ringbuf_push(nullptr, 1U), RINGBUF_ERR_NULL);
    EXPECT_EQ(ringbuf_pop(nullptr, &out), RINGBUF_ERR_NULL);
    EXPECT_EQ(ringbuf_count(nullptr), 0U);
    EXPECT_FALSE(ringbuf_is_full(nullptr));
}

}  // namespace
