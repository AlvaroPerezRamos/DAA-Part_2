#ifndef __RESULTTABLE_H__
#define __RESULTTABLE_H__

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

class ResultTable {
  std::vector<std::string> headers_;
  std::vector<std::vector<std::string>> rows_;
  std::vector<size_t> column_widths_;

 public:
  ResultTable(const std::vector<std::string>& headers) : headers_(headers) {
    column_widths_.resize(headers.size());
    update_widths(headers);
  }

  void add_row(const std::vector<std::string>& row) {
    if (row.size() != headers_.size()) {
      throw std::runtime_error("Row size doesn't match header size");
    }
    rows_.push_back(row);
    update_widths(row);
  }

  std::string to_string() const {
    std::stringstream ss;
    print_divider(ss);
    print_row(ss, headers_);
    print_divider(ss);
    for (const auto& row : rows_) {
      print_row(ss, row);
    }
    print_divider(ss);
    return ss.str();
  }

 private:
  void update_widths(const std::vector<std::string>& row) {
    for (size_t i = 0; i < row.size(); ++i) {
      column_widths_[i] = std::max(column_widths_[i], row[i].size());
    }
  }

  void print_divider(std::ostream& os) const {
    os << "+";
    for (size_t w : column_widths_) {
      os << std::string(w + 2, '-') << "+";
    }
    os << "\n";
  }

  void print_row(std::ostream& os, const std::vector<std::string>& row) const {
    os << "|";
    for (size_t i = 0; i < row.size(); ++i) {
      os << " " << std::setw(column_widths_[i]) << row[i] << " |";
    }
    os << "\n";
  }
};

#endif  // __RESULTTABLE_H__