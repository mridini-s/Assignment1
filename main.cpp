#include<iostream>
#include<fstream>
#include<string>
#include<stdexcept>
#include<ctime>

using namespace std;

//global variable declaration
const string src = "industryRecords.csv";
const string dest = "copiedRecords.csv";
const string logs = "log.txt";

bool enableLog = false;
bool skipLine = false;
ifstream inFile;
ofstream outFile;
size_t lineCount = 0;

//Obtains the current date and time for logs
string getCurrentTime() {

    time_t current =  time(nullptr);
    char timedate[100];
    //represents time as string format
    strftime(timedate, sizeof(timedate), "%d-%m-%Y %H:%M:%S", localtime(&current));
    return timedate;
}

void Initialiation() {

    //open the source file, if ot available throw a runtime error
    inFile.open(src);
    if(!inFile.is_open()) throw runtime_error("Error: cannot open src file");

    //Unwanted Emptylines in the csv is enabled or diabled for copying
    cout << "Should empty lines must be removed? (y/n): ";
    char checkEmptyChoice;
    cin >> checkEmptyChoice;
    skipLine = (checkEmptyChoice == 'y' || checkEmptyChoice == 'Y');

    //check if copied csv file already exists
    ifstream checkFile(dest);
    if(checkFile){
        char choice;
        cout<<"copied file already exists. Overwrite? (y/n): ";
        cin>> choice;
        if(choice != 'y' && choice != 'Y'){
            throw runtime_error("Operation invalid");
        }
    }
    checkFile.close();

    //Open or create a csv file for storing the copied data
    outFile.open(dest);
    if(!outFile.is_open()) throw runtime_error("Cannot create dest file");

    //Choose if logs are required
    char logchoice;
    cout<<"Enable logging?(y/n): ";
    cin>>logchoice;
    enableLog=(logchoice == 'y' || logchoice == 'Y');

    //displays status of copying done(start, total lines and the end)
    if(enableLog){
        ofstream log(logs, ios::app);
        log<<"["<<getCurrentTime()<<"] COPY STARTED\n";
    }
}

//reads each line of the file and returns it
string ReadRecord(){
    string record;
    if(getline(inFile, record)){
        return record;
    }
    return "";
}

void Process(){
    while(true){
        string record = ReadRecord();

        //breaks loop if end of the file
        if(record.empty() && inFile.eof()) break;

        //condition for record is not a tab/carriage return/newline, if so writing of that line is skipped
        if(skipLine && record.find_first_not_of("\t\r\n") == string::npos) continue;
        outFile<<record<<"\n";

        //count the number of lines
        lineCount++;
    }
}

//Termination is done in order to reduce the unwanted memory load
void Termination(){
    inFile.close();
    outFile.close();

    if(enableLog){
        //append lines to the existing log.txt file
        ofstream log(logs, ios::app);
        if(skipLine){
            log<<"Lines copied without additional empty lines: "<<lineCount<<"\n";
        } else{
            log<<"Exact lines copied with empty lines: "<<lineCount<<"\n";
        }
        log<<"========================Copy completed============================ \n";
    }

    //deleting the file if needed in case to keep the copied record as temporary memory
    char delChoice;
    cout<<"Delete copied csv? (y/n): ";
    cin>>delChoice;
    if(delChoice=='y'||delChoice=='Y'){
        //remove() is a C style method, so c_str() is required to convert a string to array of characters
        if(remove(dest.c_str())==0){
            cout<<dest<<" is deleted!!\n";
            if(enableLog){
                ofstream log(logs, ios::app);
                log<<"copied csv file is deleted\n";
            }
        }else{
            cout<<"Error deleting copied file file\n";
        }
    }
}

/** Here the default text mode is used to handle file
 * the usage of ios::binary here will handle the file in binary mode
 * here charachter convertions are not performed it reads it as it is
 * binary mode is used for reading non-textual data like images, audios
 * */
int main(){
    //try-catch block to catch errors globally
    try{
        //checks if copied file already exists, opens and initializes the required csv file, copied file and the logs
        Initialiation();
        //copies all the data from A to B, includes overwriting
        Process();
        //closes all the files and if wanted can delete the created file
        Termination();
    }catch(const std::exception &e){
        cout<<e.what()<<"\n";
    }
    return 0;
}