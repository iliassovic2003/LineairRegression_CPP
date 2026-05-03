#include "linearRegression.h"

int main()
{
    std::cout << "\n╔════════════════════════════════════════╗\n";
    std::cout << "║  LINEAR REGRESSION - PREDICTION MODE   ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";
    std::cout << std::endl;
    
    linearData dataUtils;
    
    if (!dataUtils.loadThetas())
    {
        systemBoot("Loading trained model", false);
        std::cerr << "\n✗ Failed to load thetas.txt\n";
        std::cerr << "  Have you run the training program first?\n\n";
        return 1;
    }
    systemBoot("Loading trained model", true);
    
    std::cout << "\nModel loaded successfully!\n";
    std::cout << "  θ₀ = " << std::fixed << std::setprecision(6) << dataUtils.getTheta0() << "\n";
    std::cout << "  θ₁ = " << std::fixed << std::setprecision(6) << dataUtils.getTheta1() << "\n\n";
    
    while (true)
    {
        std::string mileage_str;
        double mileage_num = -1.0;
        
        while (mileage_num < 0)
        {
            std::cout << "The Vehicle Mileage (or 'q' to quit): ";
            std::getline(std::cin, mileage_str);
            
            if (mileage_str == "q" || mileage_str == "Q" || mileage_str == "quit")
            {
                std::cout << "\n👋 Exiting program. Goodbye!" << std::endl;
                std::remove("thetas.txt");
                return 0;
            }
            
            try {
                std::stringstream ss(mileage_str);
                ss >> mileage_num;
                
                if (mileage_num < 0)
                    std::cout << "✗ Negative number not allowed. Try again.\n\n";
            } catch (const std::exception& e)
            {
                std::cout << "✗ Invalid input. Please enter a number.\n\n";
                mileage_num = -1;
            }
        }
        std::cout << std::endl;
        systemBoot("Validating Vehicle Mileage", true);
        systemBoot("Calculating estimated price", true);
        
        double scaled_mileage = mileage_num / 1000.0;
        double estimated_price = dataUtils.estimatePrice(scaled_mileage);
        double actual_price = estimated_price * 1000.0;
        
        std::cout << "\n┌──────────────────────────────────────┐\n";
        std::cout << "│  PREDICTION RESULTS                  │\n";
        std::cout << "├──────────────────────────────────────┤\n";
        std::cout << "│  Mileage:        " << std::setw(11) << std::fixed << std::setprecision(0) << mileage_num << " km      │\n";
        std::cout << "│  Estimated Price: " << std::setw(12) << std::fixed << std::setprecision(0) << actual_price << " $     │\n";
        std::cout << "└──────────────────────────────────────┘\n\n";
    }
    
    return 0;
}