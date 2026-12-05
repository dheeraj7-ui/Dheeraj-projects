#include<iostream>
using namespace std;
int main(){
    int rupees;
    cout<<"Enter the amount : ";
    cin>>rupees;
    int note;
    int chhute;
    switch(1){
        case 1: {
            note = rupees/100;
            chhute = rupees % 100;
            cout<<note<<"- 100 rupees note -/"<<endl;
        }
        case 2: {
            note = chhute/50;
            chhute = chhute % 50;
            cout<<note<<" - 50 rupees note -/"<<endl;
        }
        case 3: {
            note = chhute/20;
            chhute = chhute % 20;
            cout<<note<<" - 20 rupees note -/"<<endl;
        }
        case 4: {
            note = chhute/1;
            chhute = chhute % 1;
            cout<<note<<" - 1 rupees note -/";
        }
        break;
    }
    return 0;
}