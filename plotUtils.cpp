#include "linearRegression.h"
#include "gnuplot-iostream.h"

void linearData::plotRawData(void)
{
    if (data.empty())
    {
        std::cerr << "Error: No data to plot!" << std::endl;
        return;
    }

    try {
        Gnuplot gp;
        
        std::vector<double> mileage, price;
        for (const auto& point : data) {
            mileage.push_back(point.key);
            price.push_back(point.value);
        }
        
        gp << "set title 'Raw Data: Car Price vs Mileage'\n";
        gp << "set xlabel 'Mileage (x1000 km)'\n";
        gp << "set ylabel 'Price (x1000 $)'\n";
        gp << "set grid\n";
        gp << "set style line 1 lc rgb '#0060ad' pt 7 ps 1.5\n";
        
        gp << "plot '-' with points ls 1 title 'Data Points'\n";
        gp.send1d(boost::make_tuple(mileage, price));
        
    } catch (const std::exception& e) {
        std::cerr << "Plotting error: " << e.what() << std::endl;
    }
}

void linearData::plotRegression(void)
{
    if (data.empty())
    {
        std::cerr << "Error: No data to plot!" << std::endl;
        return;
    }

    try {
        Gnuplot gp;

        std::vector<double> mileage, price;
        for (const auto& point : data) {
            mileage.push_back(point.key);
            price.push_back(point.value);
        }

        double min_mileage = *std::min_element(mileage.begin(), mileage.end());
        double max_mileage = *std::max_element(mileage.begin(), mileage.end());
        
        min_mileage -= (max_mileage - min_mileage) * 0.1;
        max_mileage += (max_mileage - min_mileage) * 0.1;
        
        std::vector<double> line_x = {min_mileage, max_mileage};
        std::vector<double> line_y = {
            estimatePrice(min_mileage),
            estimatePrice(max_mileage)
        };
        
        gp << "set title 'Linear Regression: Car Price Prediction'\n";
        gp << "set xlabel 'Mileage (x1000 km)'\n";
        gp << "set ylabel 'Price (x1000 $)'\n";
        gp << "set grid\n";
        gp << "set style line 2 lc rgb '#dd181f' lt 1 lw 2\n";
        
        gp << "set label 1 sprintf('y = %.4f + %.4f*x', " 
           << theta0 << ", " << theta1 << ") at graph 0.05, 0.95\n";
        
        gp << "'-' with lines ls 2 title 'Regression Line'\n";
        gp << "plot '-' with lines ls 2 title 'Regression Line'\n";

        gp.send1d(boost::make_tuple(line_x, line_y));
        
    } catch (const std::exception& e) {
        std::cerr << "Plotting error: " << e.what() << std::endl;
    }
}

void linearData::plotBoth(void)
{
    if (data.empty()) {
        std::cerr << "Error: No data to plot!" << std::endl;
        return;
    }

    try {
        Gnuplot gp;
        
        std::vector<double> mileage, price;
        for (const auto& point : data) {
            mileage.push_back(point.key);
            price.push_back(point.value);
        }
        
        double min_mileage = *std::min_element(mileage.begin(), mileage.end());
        double max_mileage = *std::max_element(mileage.begin(), mileage.end());
        
        min_mileage -= (max_mileage - min_mileage) * 0.1;
        max_mileage += (max_mileage - min_mileage) * 0.1;
        
        std::vector<double> line_x = {min_mileage, max_mileage};
        std::vector<double> line_y = {
            estimatePrice(min_mileage),
            estimatePrice(max_mileage)
        };
        
        double r2 = calculateR2();
        double mse = calculateMSE();
        
        gp << "set title 'Linear Regression Analysis'\n";
        gp << "set xlabel 'Mileage (x1000 km)'\n";
        gp << "set ylabel 'Price (x1000 $)'\n";
        gp << "set grid\n";
        gp << "set key right top\n";
        gp << "set style line 1 lc rgb '#0060ad' pt 7 ps 1.5\n";
        gp << "set style line 2 lc rgb '#dd181f' lt 1 lw 2\n";
        
        gp << "set label 2 sprintf('R² = %.4f', " << r2 << ") at graph 0.03, 0.25\n";
        gp << "set label 3 sprintf('MSE = %.4f', " << mse << ") at graph 0.03, 0.20\n";
        
        gp << "plot '-' with points ls 1 title 'Data Points', "
           << "'-' with lines ls 2 title 'Regression Line'\n";
        
        gp.send1d(boost::make_tuple(mileage, price));
        gp.send1d(boost::make_tuple(line_x, line_y));
        
    } catch (const std::exception& e) {
        std::cerr << "Plotting error: " << e.what() << std::endl;
    }
}


void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayMenu() {
    std::cout << "\n╔════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Linear Regression Visualization       ║" << std::endl;
    std::cout << "╠════════════════════════════════════════╣" << std::endl;
    std::cout << "║  0 │ Raw Data Plot                     ║" << std::endl;
    std::cout << "║  1 │ Regression Line Plot              ║" << std::endl;
    std::cout << "║  2 │ Complete Analysis Plot            ║" << std::endl;
    std::cout << "║  3 │ Exit                              ║" << std::endl;
    std::cout << "╚════════════════════════════════════════╝" << std::endl;
    std::cout << "> Choice: ";
}

int main()
{
    linearData model;
    int choice;
    
    if (!model.readCSV())
    {
        std::cerr << "Failed to load data!" << std::endl;
        systemBoot("Loading CSV data", false);
        return 1;
    }
    systemBoot("Loading CSV data", true);
    
    model.sortByMileage();
    systemBoot("Sorting data by mileage", true);
    
    if (model.loadThetas())
        systemBoot("Loading trained model", true);
    else {
        systemBoot("Loading trained model", false);
        std::cout << "No Trained Model found, Quitting..." << std::endl;
        return (1);
    }
    
    while (1)
    {
        displayMenu();
        std::cin >> choice;
        
        if (std::cin.fail())
        {
            clearInput();
            std::cout << "\n✗ Invalid input! Please enter a number." << std::endl;
            continue;
        }
        
        clearInput();
        
        switch(choice) {
            case 0:
                std::cout << "\n📊 Plotting raw data points..." << std::endl;
                model.plotRawData();
                std::cout << "✓ Plot displayed!" << std::endl;
                break;
                
            case 1:
                std::cout << "\n📈 Plotting regression line..." << std::endl;
                model.plotRegression();
                std::cout << "✓ Plot displayed!" << std::endl;
                break;
                
            case 2:
                std::cout << "\n📊 Plotting complete analysis..." << std::endl;
                model.plotBoth();
                std::cout << "✓ Plot displayed!" << std::endl;
                break;
                
            case 3:
                std::cout << "\n👋 Exiting program. Goodbye!" << std::endl;
                return 0;
                
            default:
                std::cout << "\n✗ Invalid choice! Please enter 0-4." << std::endl;
        }
    }
    
    return 0;
}