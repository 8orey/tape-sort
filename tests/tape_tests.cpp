#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include "tape/Logger.hpp"
#include "tape/TapeConfig.hpp"
#include "tape/tapes/DelayedTape.hpp"
#include "tape/tapes/ITape.hpp"
#include "tape/tapes/LogTape.hpp"
#include "tape/tapes/StreamTape.hpp"

using testing::AnyNumber;
using testing::Return;

namespace {

class MockTape : public tape::ITape {
public:
  MOCK_METHOD(std::int32_t, read, (), (override));
  MOCK_METHOD(std::streampos, carrette, (), (const, override));
  MOCK_METHOD(void, write, (std::int32_t), (override));
  MOCK_METHOD(void, next, (), (override));
  MOCK_METHOD(void, prev, (), (override));
  MOCK_METHOD(void, rewind, (), (override));
  MOCK_METHOD(bool, isEnd, (), (const, override));
};

} // namespace

TEST(TapeConfigTest, LoadParsesAllFields) {
  auto path = std::filesystem::temp_directory_path() / "tape_config_test.txt";
  {
    std::ofstream file(path);
    file << "delay_read 10\n";
    file << "delay_write 20\n";
    file << "delay_shift 30\n";
    file << "delay_rewind 40\n";
  }

  auto config = tape::TapeConfig::load(path);

  EXPECT_EQ(config.delay_read, tape::clock_t{10});
  EXPECT_EQ(config.delay_write, tape::clock_t{20});
  EXPECT_EQ(config.delay_shift, tape::clock_t{30});
  EXPECT_EQ(config.delay_rewind, tape::clock_t{40});

  std::filesystem::remove(path);
}

TEST(StreamTapeTest, ReadWriteAndNavigation) {
  std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);

  auto write_int = [&](std::int32_t v) {
    ss.write(reinterpret_cast<const char *>(&v), sizeof(v));
  };

  write_int(1);
  write_int(2);
  ss.seekg(0);
  ss.seekp(0);

  tape::StreamTape tape(ss);

  EXPECT_EQ(tape.read(), 1);
  tape.next();
  EXPECT_EQ(tape.read(), 2);
  tape.prev();
  EXPECT_EQ(tape.read(), 1);

  tape.next();
  tape.write(5);

  tape.rewind();
  EXPECT_EQ(tape.read(), 1);
  tape.next();
  EXPECT_EQ(tape.read(), 5);
}

TEST(LogTapeTest, StatisticsAndForwarding) {
  auto mock = std::make_unique<MockTape>();

  EXPECT_CALL(*mock, carrette()).Times(AnyNumber()).WillRepeatedly(Return(0));
  EXPECT_CALL(*mock, read()).Times(1).WillOnce(Return(42));
  EXPECT_CALL(*mock, write(7)).Times(1);
  EXPECT_CALL(*mock, next()).Times(1);
  EXPECT_CALL(*mock, prev()).Times(1);
  EXPECT_CALL(*mock, rewind()).Times(1);

  tape::LogTape log_tape("test", std::move(mock), tape::Logger::null_logger());

  EXPECT_EQ(log_tape.read(), 42);
  log_tape.write(7);
  log_tape.next();
  log_tape.prev();
  log_tape.rewind();

  auto stats = log_tape.get_statistics();
  EXPECT_EQ(stats.read, 1u);
  EXPECT_EQ(stats.write, 1u);
  EXPECT_EQ(stats.next, 1u);
  EXPECT_EQ(stats.prev, 1u);
  EXPECT_EQ(stats.rewind, 1u);
}

TEST(DelayedTapeTest, ForwardsCallsToInnerTape) {
  auto mock = std::make_unique<MockTape>();

  EXPECT_CALL(*mock, read()).Times(1).WillOnce(Return(5));
  EXPECT_CALL(*mock, write(9)).Times(1);
  EXPECT_CALL(*mock, next()).Times(1);
  EXPECT_CALL(*mock, prev()).Times(1);
  EXPECT_CALL(*mock, rewind()).Times(1);
  EXPECT_CALL(*mock, isEnd()).Times(1).WillOnce(Return(true));
  EXPECT_CALL(*mock, carrette()).Times(1).WillOnce(Return(0));

  tape::TapeConfig config;
  config.delay_read = tape::clock_t{0};
  config.delay_write = tape::clock_t{0};
  config.delay_shift = tape::clock_t{0};
  config.delay_rewind = tape::clock_t{0};

  tape::DelayedTape delayed(std::move(mock), config);

  EXPECT_EQ(delayed.read(), 5);
  delayed.write(9);
  delayed.next();
  delayed.prev();
  delayed.rewind();
  EXPECT_TRUE(delayed.isEnd());
  EXPECT_EQ(delayed.carrette(), 0);
}
