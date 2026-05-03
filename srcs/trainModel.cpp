#include "linearRegression.h"

int main()
{
    std::cout << "\n╔════════════════════════════════════════╗\n";
    std::cout << "║  LINEAR REGRESSION - TRAINING MODE     ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";
    std::cout << std::endl;

    linearData  dataUtils;
    
    if (!dataUtils.readCSV())
    {
        std::cerr << "\n✗ Failed to load data.csv\n";
        systemBoot("Loading dataset", false);
        return 1;
    }
    systemBoot("Loading dataset", true);
    
    systemBoot("Sorting data by mileage", true);
    dataUtils.sortByMileage();
    
    systemBoot("Initializing gradient descent", true);
    dataUtils.trainModel(ITERATIONS, LEARNING_RATE);

    if (dataUtils.saveThetas())
    {
        systemBoot("Saving model parameters", true);
        std::cout << "\n✓ Model saved to thetas.txt\n✓ You can now use predict program!\n";
    } else {
        systemBoot("Saving model parameters", false);
        return 1;
    }
    return 0;
}