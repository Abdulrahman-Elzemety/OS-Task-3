#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    // Read page numbers from txt file
    int pages[100];
    int total = 0;
    ifstream file("pages.txt");
    while (file >> pages[total])
    {
        total++;
    }
    file.close();

    // Header in print
    cout << "Frames   Faults Per 1000" << endl;

    // Run program for frame sizes 1–5
    for (int frames = 1; frames <= 5; frames++)
    {
        int frame[5];
        int age[5];
        int faults = 0;

        // Memory and age arrays
        for (int i = 0; i < frames; i++)
        {
            frame[i] = -1;
            age[i] = 0;
        }

        // Loop for all pages
        for (int i = 0; i < total; i++)
        {
            int page = pages[i];
            bool found = false;

            // Update age for least recent used algo
            for (int j = 0; j < frames; j++)
            {
                age[j] = age[j] / 2;
            }

            // Check if page already in memory
            for (int j = 0; j < frames; j++)
            {
                if (frame[j] == page)
                {
                    found = true;
                    age[j] = age[j] + 128;
                }
            }

            // Replace least recent used page
            if (found == false)
            {
                faults++;
                int min = 0;
                for (int j = 1; j < frames; j++)
                {
                    if (age[j] < age[min])
                    {
                        min = j;
                    }
                }
                frame[min] = page;
                age[min] = 128;
            }
        }

        // Calculate and print result
        float result = faults * 1000.0 / total;
        cout << frames << "        " << result << endl;
    }
    return 0;
}