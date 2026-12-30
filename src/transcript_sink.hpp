// transcript_sink.hpp — writes timestamped Str transcript packets to JSONL/text file.
#ifndef LAMFLOW_WHISPER_TRANSCRIPT_SINK_HPP_
#define LAMFLOW_WHISPER_TRANSCRIPT_SINK_HPP_

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

#include <lamflow/flow.hpp>

namespace lamflow_whisper {

class TranscriptSink : public lamflow::Kernel {
 public:
  static void GetContract(lamflow::Contract& c) {
    c.InputSetBuiltin(0, LAMFLOW_TYPE_STR);
  }

  lamflow::Status Initialize(lamflow::Context& cc) override {
    output_path_ = cc.OptionStr("output_path", "");
    print_stderr_ = cc.OptionBool("print_stderr", false);
    return lamflow::Status::Ok();
  }

  lamflow::Status BeginRun(lamflow::Context& cc) override {
    CloseFile();
    if (!output_path_.empty()) {
      const std::filesystem::path p(output_path_);
      if (p.has_parent_path()) {
        std::error_code ec;
        std::filesystem::create_directories(p.parent_path(), ec);
      }
      out_.open(output_path_, std::ios::out | std::ios::trunc);
      if (!out_) {
        return cc.Fail(("TranscriptSink: failed to open output_path: " + output_path_).c_str());
      }
    }
    return lamflow::Status::Ok();
  }

  lamflow::Status Process(lamflow::Context& cc) override {
    const lamflow::Packet pkt = cc.Input(0);
    const char* line_cstr = nullptr;
    if (!pkt.AsStr(&line_cstr) || !line_cstr) {
      return cc.Fail("TranscriptSink: expected STR packet");
    }
    const std::string line(line_cstr);
    if (out_.is_open()) {
      out_ << line << '\n';
      if (!out_.good()) {
        return cc.Fail("TranscriptSink: write failed");
      }
    }
    if (print_stderr_) {
      std::fprintf(stderr, "[transcript] %s\n", line.c_str());
    }
    cc.CounterAdd("transcript.written", 1);
    return lamflow::Status::Ok();
  }

  lamflow::Status EndRun(lamflow::Context& /*cc*/) override {
    CloseFile();
    return lamflow::Status::Ok();
  }

  lamflow::Status Shutdown(lamflow::Context& /*cc*/) override {
    CloseFile();
    return lamflow::Status::Ok();
  }

 private:
  void CloseFile() {
    if (out_.is_open()) {
      out_.flush();
      out_.close();
    }
  }

  std::string output_path_;
  bool print_stderr_ = false;
  std::ofstream out_;
};

}  // namespace lamflow_whisper

#endif  // LAMFLOW_WHISPER_TRANSCRIPT_SINK_HPP_
