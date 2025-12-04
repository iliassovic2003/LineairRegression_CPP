#pragma once

# include <iostream>
# include <fstream>
# include <sstream>
# include <vector>
# include <algorithm>
# include <random>
# include <thread>
# include <chrono>
# include <iomanip>
# include <cmath>

# ifndef ITERATIONS
#  define ITERATIONS 100
# endif

# ifndef LEARNING_RATE
#  define LEARNING_RATE 1.5
# endif

struct  csvDATA
{
    double      key;
    double      value;
};

class   linearData
{
    private:
        std::vector<csvDATA>    data;
        double theta0;
        double theta1;
        double key_mean;
        double value_mean;
        double key_std;
        double value_std;

        void        normalizeData(void);
        void        denormalizeThetas(void);
    public:
        linearData();
        bool        readCSV(void);
        void        sortByMileage(void);
        void        trainModel(int iterations, double learningRate);
        double      estimatePrice(double mileage) const;

        double      calculateMSE(void) const;
        double      calculateR2(void) const;

        bool        loadThetas(void);
        bool        saveThetas(void) const;

        double      getTheta0(void) const;
        double      getTheta1(void) const;

        void        plotRawData(void);
        void        plotRegression(void);
        void        plotBoth(void);

        ~linearData();

};

void    systemBoot(const std::string& message, bool success);
