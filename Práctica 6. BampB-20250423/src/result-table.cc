#include "../include/result-table.h"

/**
 * @brief Adds a row to the table.
 * @param row The row to be added.
 */
void ResultTable::add_row(const std::vector<std::string>& row) {
  if (row.size() != headers_.size()) {
    throw std::invalid_argument("Row size " + std::to_string(row.size()) +
                                " doesn't match header size " +
                                std::to_string(headers_.size()));
  }
  rows_.push_back(row);
  update_column_widths(row);
}

/**
 * @brief Adds a new row to the table with a string representation.
 * @param row The string representation of the row to be added.
 */
void ResultTable::add_row(const std::string& row) {
  std::istringstream iss(row);
  std::string token;
  std::vector<std::string> row_vector;
  while (std::getline(iss, token, ' ')) {
    row_vector.push_back(token);
  }
  rows_.push_back

  (row_vector);
  update_column_widths(row_vector);
}

/**
 * @brief Removes a row from the table.
 * @param row The string representation of the row to be removed.
 */
void ResultTable::remove_row(std::string row) {
  auto it = std::remove_if(
      rows_.begin(), rows_.end(),
      [&row](const std::vector<std::string>& r) { return r[0] == row; });
  if (it != rows_.end()) {
    rows_.erase(it, rows_.end());
  } else {
    throw std::invalid_argument("Row not found: " + row);
  }
}

/**
 * @brief Converts the table to a string representation.
 * @return The string representation of the table.
 */
std::string ResultTable::to_string() const {
  auto sorted_rows = get_sorted_rows();
  std::stringstream ss;
  print_table(ss, sorted_rows);
  return ss.str();
}

/**
 * @brief Updates the column widths based on the current rows in the table.
 */
void ResultTable::update_column_widths(const std::vector<std::string>& row) {
  for (size_t i = 0; i < row.size(); ++i) {
    column_widths_[i] = std::max(column_widths_[i], row[i].length());
  }
}

/**
 * @brief Sorts the rows of the table based on the first column and, if
 * applicable, the [LRC] column.
 * @return A vector of sorted rows.
 */
std::vector<std::vector<std::string>> ResultTable::get_sorted_rows() const {
  auto sorted_rows = rows_;

  // Encontrar el índice de la columna [LRC] si existe
  int lrc_index = -1;
  for (size_t i = 0; i < headers_.size(); ++i) {
    if (headers_[i] == "[LRC]" || headers_[i] == "sub_dim") {
      lrc_index = i;
      break;
    }
  }

  std::sort(sorted_rows.begin(), sorted_rows.end(),
            [lrc_index, this](const auto& a, const auto& b) {
              // Primero ordenar por Instance (columna 0)
              try {
                int instance_a = std::stoi(a[0]);
                int instance_b = std::stoi(b[0]);
                if (instance_a != instance_b) {
                  return instance_a < instance_b;
                }
              } catch (const std::exception&) {
                if (a[0] != b[0]) {
                  return a[0] < b[0];
                }
              }

              // Si hay columna [LRC], ordenar por ella como segundo criterio
              if (lrc_index != -1 && lrc_index < static_cast<int>(a.size())) {
                try {
                  int lrc_a = std::stoi(a[lrc_index]);
                  int lrc_b = std::stoi(b[lrc_index]);
                  if (lrc_a != lrc_b) {
                    return lrc_a < lrc_b;
                  }
                } catch (const std::exception&) {
                  if (a[lrc_index] != b[lrc_index]) {
                    return a[lrc_index] < b[lrc_index];
                  }
                }
              }

              // Si todo es igual, mantener el orden original
              return false;
            });

  return sorted_rows;
}

/**
 * @brief Prints the table to the specified output stream.
 * @param os The output stream to print the table to.
 * @param rows The rows to be printed.
 */
void ResultTable::print_table(
    std::ostream& os, const std::vector<std::vector<std::string>>& rows) const {
  print_divider(os);
  print_row(os, headers_);
  print_divider(os);

  for (const auto& row : rows) {
    print_row(os, row);
  }

  print_divider(os);
}

/**
 * @brief Prints the headers of the table to the specified output stream.
 * @param os The output stream to print the headers to.
 */
void ResultTable::print_divider(std::ostream& os) const {
  os << "+";
  for (size_t width : column_widths_) {
    os << std::string(width + 2, '-') << "+";
  }
  os << "\n";
}

/**
 * @brief Prints a row of the table to the specified output stream.
 * @param os The output stream to print the row to.
 * @param row The row to be printed.
 */
void ResultTable::print_row(std::ostream& os,
                          const std::vector<std::string>& row) const {
  os << "|";
  for (size_t i = 0; i < row.size(); ++i) {
    os << " " << std::setw(column_widths_[i]) << row[i] << " |";
  }
  os << "\n";
}