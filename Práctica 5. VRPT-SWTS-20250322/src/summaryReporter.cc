
// SummaryReporter.cpp
#include <algorithm>
#include <numeric>

#include "../includes/summaryReporter.h"

void SummaryReporter::record_instance(
    const std::vector<CollectionRouteBuilder::Route>& collection_routes,
    const std::vector<TransportRouteBuilder::TransportRoute>& transport_routes,
    double execution_time) {
  InstanceStats stats;
  stats.instance_number = instances_stats_.size() + 1;
  stats.collection_vehicles = collection_routes.size();
  stats.transport_vehicles = transport_routes.size();
  stats.execution_time = execution_time;

  // Calculate collection stats
  stats.collection_time = 0.0;
  stats.total_distance = 0.0;
  stats.total_demand = 0.0;

  for (const auto& route : collection_routes) {
    stats.collection_time += route.total_time;
    stats.total_distance += route.total_distance;
    stats.total_demand += route.total_demand;
  }

  // Calculate transport stats
  stats.transport_time = 0.0;
  stats.total_waste = 0.0;

  for (const auto& route : transport_routes) {
    stats.transport_time += route.total_time;
    stats.total_distance += route.total_distance;
    stats.total_waste += route.total_waste;
  }

  instances_stats_.push_back(stats);
}

void SummaryReporter::generate_summary_report() const {
  if (instances_stats_.empty()) {
    std::cout << "\nNo instances processed to generate summary.\n";
    return;
  }

  // Calculate averages
  double avg_collection_vehicles, avg_transport_vehicles;
  double avg_collection_time, avg_transport_time;
  double avg_total_distance, avg_total_demand, avg_total_waste;
  double avg_execution_time;

  calculate_averages(instances_stats_, avg_collection_vehicles,
                     avg_transport_vehicles, avg_collection_time,
                     avg_transport_time, avg_total_distance, avg_total_demand,
                     avg_total_waste, avg_execution_time);

  // Print summary report
  std::cout << "\n=============================================\n";
  std::cout << "          RESUMEN GENERAL DE EJECUCIÓN\n";
  std::cout << "=============================================\n\n";

  std::cout << "Número total de instancias procesadas: "
            << instances_stats_.size() << "\n\n";

  std::cout << "FASE DE RECOLECCIÓN:\n";
  std::cout << "---------------------------------------------\n";
  std::cout << std::left << std::setw(35) << "Vehículos promedio:" << std::fixed
            << std::setprecision(2) << avg_collection_vehicles << "\n";
  std::cout << std::left << std::setw(35)
            << "Tiempo promedio:" << format_time(avg_collection_time) << "\n";
  std::cout << std::left << std::setw(35)
            << "Demanda promedio recolectada:" << avg_total_demand
            << " unidades\n";
  std::cout << std::left << std::setw(35)
            << "Distancia promedio recorrida:" << avg_total_distance
            << " km\n\n";

  std::cout << "FASE DE TRANSPORTE:\n";
  std::cout << "---------------------------------------------\n";
  std::cout << std::left << std::setw(35)
            << "Vehículos promedio:" << avg_transport_vehicles << "\n";
  std::cout << std::left << std::setw(35)
            << "Tiempo promedio:" << format_time(avg_transport_time) << "\n";
  std::cout << std::left << std::setw(35)
            << "Residuos promedio transportados:" << avg_total_waste
            << " unidades\n\n";

  std::cout << "GLOBAL:\n";
  std::cout << "---------------------------------------------\n";
  std::cout << std::left << std::setw(35)
            << "Tiempo promedio de ejecución:" << std::setprecision(4)
            << avg_execution_time << " segundos\n";
  std::cout << "=============================================\n";
}

std::string SummaryReporter::format_time(double minutes) {
  int hours = static_cast<int>(minutes) / 60;
  int mins = static_cast<int>(minutes) % 60;
  return std::to_string(hours) + "h " + std::to_string(mins) + "min";
}

void SummaryReporter::calculate_averages(
    const std::vector<InstanceStats>& stats, double& avg_collection_vehicles,
    double& avg_transport_vehicles, double& avg_collection_time,
    double& avg_transport_time, double& avg_total_distance,
    double& avg_total_demand, double& avg_total_waste,
    double& avg_execution_time) {
  avg_collection_vehicles = 0.0;
  avg_transport_vehicles = 0.0;
  avg_collection_time = 0.0;
  avg_transport_time = 0.0;
  avg_total_distance = 0.0;
  avg_total_demand = 0.0;
  avg_total_waste = 0.0;
  avg_execution_time = 0.0;

  for (const auto& stat : stats) {
    avg_collection_vehicles += stat.collection_vehicles;
    avg_transport_vehicles += stat.transport_vehicles;
    avg_collection_time += stat.collection_time;
    avg_transport_time += stat.transport_time;
    avg_total_distance += stat.total_distance;
    avg_total_demand += stat.total_demand;
    avg_total_waste += stat.total_waste;
    avg_execution_time += stat.execution_time;
  }

  size_t count = stats.size();
  avg_collection_vehicles /= count;
  avg_transport_vehicles /= count;
  avg_collection_time /= count;
  avg_transport_time /= count;
  avg_total_distance /= count;
  avg_total_demand /= count;
  avg_total_waste /= count;
  avg_execution_time /= count;
}
