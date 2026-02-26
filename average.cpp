#include <iostream>
using namespace std;
int main(int argc , char *argv[] ){
    if(argc == 1){
        cout << "Please input numbers to find average.";
        return 0;
    } 
    double sum = 0;
    for(int i = 1 ; i < argc ; i++){
        sum += atof(argv[i]);
    } 
    double avg = sum / (argc-1);
    cout << "---------------------------------" << "\n";
    cout << "Average of " << argc-1 << " numbers" << " = " << avg << "\n";
    cout << "---------------------------------" << "\n";
    return 0;
}
