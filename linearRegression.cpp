#include "linearRegression.h"

void systemBoot(const std::string& message, bool success) 
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
    std::uniform_int_distribution<> dot_delay(100, 300);
    std::uniform_int_distribution<> msg_delay(400, 800);
    std::uniform_int_distribution<> dot_count_dis(0, 2);
    
    std::cout << "> " << message;
    std::cout.flush();
    
    int dots = 3 + dot_count_dis(gen);
    for (int i = 0; i < dots; i++) 
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(dot_delay(gen)));
        std::cout << ".";
        std::cout.flush();
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(msg_delay(gen)));
    
    int total_length = message.length() + dots + 2;
    int spaces_needed = 40 - total_length;
    if (spaces_needed < 1) spaces_needed = 1;
    
    if (success)
        std::cout << std::string(spaces_needed, ' ') << "\033[0;32m[OK]\033[0m" << std::endl;
    else
        std::cout << std::string(spaces_needed, ' ') << "\033[0;31m[KO]\033[0m" << std::endl;
}

linearData::linearData() : theta0(0.0), theta1(0.0),
    key_mean(0.0), value_mean(0.0), key_std(1.0), value_std(1.0) {}

linearData::~linearData() {};


bool linearData::readCSV()
{
    std::ifstream file("data.csv");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open data.csv"<< std::endl;
        return false;
    }
    
    std::string line;

    std::getline(file, line);    
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string key_str, value_str;
        
        if (std::getline(ss, key_str, ',') && std::getline(ss, value_str, ','))
        {
            try {
                csvDATA point;
                point.key = std::stod(key_str) / 1000.0;
                point.value = std::stod(value_str) / 1000.0;
                data.push_back(point);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Skipping invalid line: " << line << std::endl;
            }
        }
    }
    file.close();
    return !data.empty();
}

void        linearData::sortByMileage()
{
    std::sort(data.begin(), data.end(), 
        [](const csvDATA& a, const csvDATA& b) {
            return a.key < b.key;
        });
}

double      linearData::getTheta0(void) const {
    return  theta0;
}

double      linearData::getTheta1(void) const {
    return  theta1;
}

double linearData::estimatePrice(double mileage) const {
    return  theta0 + (theta1 * mileage);
}

void    linearData::trainModel(int iterations, double learningRate)
{
    if (data.empty()) 
    {
        std::cerr << "Error: No data to train on!" << std::endl;
        return;
    }
    normalizeData();
    
    double m = static_cast<double>(data.size());
    
    for (int iter = 0; iter < iterations; iter++)
    {
        double sum_error_theta0 = 0.0;
        double sum_error_theta1 = 0.0;
        
        for (size_t i = 0; i < data.size(); i++)
        {
            double norm_key = (data[i].key - key_mean) / key_std;
            double norm_value = (data[i].value - value_mean) / value_std;
            
            double prediction = theta0 + (theta1 * norm_key);
            double error = prediction - norm_value;
            
            sum_error_theta0 += error;
            sum_error_theta1 += error * norm_key;
        }
        
        double tmpTheta0 = learningRate * (sum_error_theta0 / m);
        double tmpTheta1 = learningRate * (sum_error_theta1 / m);
        
        theta0 -= tmpTheta0;
        theta1 -= tmpTheta1;
    }
    
    denormalizeThetas();
}

void linearData::normalizeData(void)
{
    if (data.empty())
        return;
    
    double sum_key = 0, sum_value = 0;
    for (const auto& point : data)
    {
        sum_key += point.key;
        sum_value += point.value;
    }
    key_mean = sum_key / data.size();
    value_mean = sum_value / data.size();
    
    double sum_key_sq = 0, sum_value_sq = 0;
    for (const auto& point : data)
    {
        sum_key_sq += (point.key - key_mean) * (point.key - key_mean);
        sum_value_sq += (point.value - value_mean) * (point.value - value_mean);
    }
    key_std = std::sqrt(sum_key_sq / data.size());
    value_std = std::sqrt(sum_value_sq / data.size());
    
    if (key_std < 1e-10)
        key_std = 1.0;
    if (value_std < 1e-10)
        value_std = 1.0;
}

void linearData::denormalizeThetas(void)
{
    double original_theta1 = theta1 * (value_std / key_std);
    double original_theta0 = value_mean - original_theta1 * key_mean + theta0 * value_std;
    
    theta0 = original_theta0;
    theta1 = original_theta1;
}

double linearData::calculateMSE(void) const
{
    if (data.empty())
        return 0.0;
    
    double sum_squared_error = 0.0;
    for (const auto& point : data) {
        double prediction = estimatePrice(point.key);
        double error = prediction - point.value;
        sum_squared_error += error * error;
    }
    
    return sum_squared_error / data.size();
}

double linearData::calculateR2(void) const
{
    if (data.empty())
        return 0.0;
    
    double mean = 0.0;
    for (const auto& point : data)
        mean += point.value;
    mean /= data.size();
    
    double ss_tot = 0.0;
    double ss_res = 0.0;
    
    for (const auto& point : data)
    {
        double prediction = estimatePrice(point.key);
        ss_tot += (point.value - mean) * (point.value - mean);
        ss_res += (point.value - prediction) * (point.value - prediction);
    }
    
    if (ss_tot < 1e-10)
        return 0.0;
    
    return 1.0 - (ss_res / ss_tot);
}

bool        linearData::saveThetas(void) const
{
    std::ofstream file("thetas.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not create thetas.txt" << std::endl;
        return false;
    }
    
    file << std::fixed << std::setprecision(15);
    file << theta0 << std::endl;
    file << theta1 << std::endl;
    
    file.close();
    return true;
}

bool        linearData::loadThetas(void)
{
    std::ifstream file("thetas.txt");
    if (!file.is_open())
        return false;
    
    file >> theta0 >> theta1;
    file.close();
    return true;
}
