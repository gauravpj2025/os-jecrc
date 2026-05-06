#include<iostream>
#include<iomanip>
#include<vector>
#include<string> // we need this for using vector<string>

using namespace std;

int main(){
    int column ,rows;

    cout<<"this is the program to print the tables"<<endl;
    cout<<endl;

    cout<<"please enter the number of columns you want n your table"<<endl;
    cin >> column;

    cout<<"please enter the number of rows you want in your table"<<endl;
    cin >> rows;

    // so till now we have taken input of our rows and columns now we have to assign label to our column for that 
    vector<string> headers(column);// again here header is not a keyword its just a variable name

    // now we have created the spcae and format to take input for the vector string now 
    // we are going to create empty rows and columns where our data can be placed

    vector<vector<string>> data(rows,vector<string>(column));

    //(size, value_to_fill_with) this is how the above is working
  
    // so our skeleton has been setlled up now we will start forming the loops so that 
    // so that our data is filled perfectly 

    cout<<"please start writing the values for your table accordingly"<<endl;

    cout<<"now please start giving your column names"<<endl;
    for(int i = 0 ; i<column ; i++){
        cout<<"enter column "<<i+1<<" "<<endl;
        cin>>headers[i];
    }
    for(int i = 0 ; i<rows ; i++){
        cout<<"please write the value for row "<<i+1<<endl;
        for(int j=0 ; j<column ; j++){
            cout<<j+1<<". "<< "column "<<headers[j]<<" ";
            cin>>data[i][j];
        }
    }

    cout<<endl;

    cout << endl << "========================================" << endl;
    cout << "         Here is your table" << endl;
    cout << "========================================" << endl;



    const int columnWidth = 15;
    for(int i = 0 ; i<column; i++){
       cout<<left << setw(columnWidth)<<headers[i];        
    }
  cout<<endl;

    for(int i =0 ; i<column*30 ; i++){
        cout<<"-"; 
    }
cout<<endl;
    // now we will print rows
    for(int i = 0 ; i<rows ; i++){
        for(int j=0 ; j<column ; j++){
            cout<<left<<setw(columnWidth)<<data[i][j];
        }
        cout<<endl;
    }        
    return 0;
}
