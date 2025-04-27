#include "../include/main-functions.h"

int main(int argc, char* argv[]) {
  try {
    ArgumentParser parser(argc, argv);
    ProgramOptions options = parser.parse();

    if (options.help) {
      print_help(argv[0]);
      return 0;
    }

    auto [output_stream, file_stream] = process_output_stream(argc, argv);
    std::ostream& os = *output_stream;

    if (options.batch_mode) {
      process_batch(options, os);
    } else if (options.single_file_mode) {
      process_single(options, os);
    } else {
      print_help(argv[0], os);
      return 1;
    }
  } catch (const std::exception& e) {
    std::cerr << "\nError: " << e.what() << "\n\n";
    print_help(argv[0], std::cerr);
    return 1;
  }

  return 0;
}
