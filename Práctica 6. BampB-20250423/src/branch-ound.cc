#include "../include/branch-bound.h"

double BranchBound::CalculateUpperBound(const Problem& problem,
                                        const Node& node) const {
  double current_diversity = node.diversity;
  int remaining = problem.getSubDimension() - node.level;

  if (remaining <= 0) {
    return current_diversity;
  }

  double max_additional = 0.0;
  for (size_t i = 0; i < problem.getSize(); ++i) {
    if (!node.selected[i]) {
      double max_dist = 0.0;
      for (size_t j = 0; j < problem.getSize(); ++j) {
        if (node.selected[j]) {
          double dist = problem.getElement(i).distanceTo(problem.getElement(j));
          if (dist > max_dist) {
            max_dist = dist;
          }
        }
      }
      max_additional += max_dist;
    }
  }

  return current_diversity + max_additional;
}

Solution BranchBound::Run(const Problem& problem) {
  startTimer();

  Solution best_solution;
  double best_diversity = 0.0;
  std::priority_queue<Node> pq;

  // Inicializar nodo raíz correctamente
  Node root;
  root.selected.resize(problem.getSize(), false);
  root.level = 0;
  root.diversity = 0.0;
  root.upper_bound = CalculateUpperBound(problem, root);
  pq.push(root);

  while (!pq.empty()) {
    Node current = pq.top();
    pq.pop();
    nodes_visited_++;  // Incrementar nodos visitados solo al expandir

    if (current.upper_bound <= best_diversity) {
      continue;
    }

    if (current.level == problem.getSubDimension()) {
      if (current.diversity > best_diversity) {
        best_diversity = current.diversity;
        std::vector<Point> selected_points;
        for (size_t i = 0; i < problem.getSize(); ++i) {
          if (current.selected[i]) {
            selected_points.push_back(problem.getElement(i));
          }
        }
        best_solution = Solution(selected_points);
      }
      continue;
    }

    for (size_t i = 0; i < problem.getSize(); ++i) {
      if (!current.selected[i]) {
        Node child = current;
        child.selected[i] = true;
        child.level++;

        double new_diversity = current.diversity;
        for (size_t j = 0; j < problem.getSize(); ++j) {
          if (current.selected[j]) {
            new_diversity +=
                problem.getElement(i).distanceTo(problem.getElement(j));
          }
        }
        child.diversity = new_diversity;
        child.upper_bound = CalculateUpperBound(problem, child);

        if (child.upper_bound > best_diversity) {
          pq.push(child);
        }
      }
    }
  }

  stopTimer();
  return best_solution;
}
