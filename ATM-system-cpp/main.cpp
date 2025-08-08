#include <iostream> 
#include <string>
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <vector>
#include <cctype>
#include <fstream>
#include <ctime>


using namespace std;


const string ClientFileName = "AllClientsDataInLine.txt";

struct stClientData {

    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
};

void MainMenueScreen(vector<stClientData>&vClients);
void Login();

stClientData CurrentClient;

enum enMainMenueOptions {
    eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3,
    eCheckBalance = 4, eLogout = 5
};

vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    size_t Pos = 0;
    string Word = "";

    while ((Pos = S1.find(Delim)) != std::string::npos)
    {
        Word = S1.substr(0, Pos);

        if (Word != "")
        {
            vString.push_back(Word);
        }

        S1.erase(0, Pos + Delim.length());
    }

    if (!S1.empty())
    {
        vString.push_back(S1);
    }

    return vString;
}

string ConvertRecordToLine(stClientData Client, string Seperator = "#//#")
{
    string Line = "";

    Line += Client.AccountNumber + Seperator;
    Line += Client.PinCode + Seperator;
    Line += Client.Name + Seperator;
    Line += Client.Phone + Seperator;
    Line += to_string(Client.AccountBalance);

    return Line;
}

stClientData ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    stClientData Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

vector<stClientData> LoadDataFromFileToVector(string FileName)
{
    vector<stClientData> vClient;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        stClientData Client;
        string Line;
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClient.push_back(Client);
        }

        MyFile.close();
    }

    return vClient;
}

vector<stClientData> SaveClientDataToFile(string FileName, vector<stClientData>vClient)
{
    stClientData Client;
    fstream MyFile;
    string Line = "";

    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        for (stClientData& C : vClient)
        {
           
                Line = ConvertRecordToLine(C);
                MyFile << Line << endl;

        }

        MyFile.close();
    }

    return vClient;
}

bool FindClientByAccountNumber(string AccountNumber, vector<stClientData>& vClient, stClientData& Client)
{
    for (stClientData& C : vClient)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool FindClientByAccountNumberAndPinCode(string AccountNumber, string PinCode, vector<stClientData>& vClients, stClientData& Client)
{
    for (stClientData& C : vClients)
    {
        if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

void GoBackToMainMenue(vector<stClientData>&vClients)
{
    cout << "Press any key to go back to Main Menue...\n";
    system("pause>0");

    MainMenueScreen(vClients);
}

string ReadAccountNumber()
{
    string AccountNumber = "";

    cout << "Enter Account Number?\n";
    getline(cin, AccountNumber);

    return AccountNumber;
}

string ReadPinCode()
{
    string PinCode = "";

    cout << "Enter Pin Code?\n";
    getline(cin, PinCode);

    return PinCode;
}

void UpdateClientInVector(vector<stClientData>& vClients, stClientData& Client)
{
    for (stClientData& C : vClients)
    {
        if (C.AccountNumber == CurrentClient.AccountNumber)
        {
            C = CurrentClient;
            break;
        }
    }

}

short ReadMainMenueScreenOption()
{
    short Option = 0;

    do {
        cout << "Choose what do you want to do? (1 to 5)?\n";
        cin >> Option;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid Input. Enter again (1 to 5)?\n";
            cin >> Option;
        }

    } while (Option <= 0 || Option > 5);

    return Option;
}

short ReadQuickWithdrawScreenOption(vector<stClientData>&vClients)
{
    short Option = 0;

    do {
        cout << "Choose what do you want to do? (1 to 9)?\n";
        cin >> Option;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid Input. Enter again (1 to 9)?\n";
            cin >> Option;
        }

    } while (Option <= 0 || Option > 9);

    if (Option == 0)
    {
        GoBackToMainMenue(vClients);
    }

    return Option;
}

void PerformQuickWithdrawMenueOption(short QuickWithdrawOptions, vector<stClientData>&vClients)
{
    char Confirm = 'y';

    if (QuickWithdrawOptions == 9)
    {
        GoBackToMainMenue(vClients);
        return;
    }

    short Amount[] = { 20, 50, 100, 200, 400, 600, 800, 1000 };
    short AmountSelected = Amount[QuickWithdrawOptions - 1];


    if (AmountSelected <= CurrentClient.AccountBalance)
    {
        cout << "Are you sure you want to withdraw " << AmountSelected << "? (y/n):";
        cin >> Confirm;
        if (tolower(Confirm) == 'y')
        {
            CurrentClient.AccountBalance -= AmountSelected;

            UpdateClientInVector(vClients, CurrentClient);

            SaveClientDataToFile(ClientFileName, vClients);
            cout << "Done successfully. New balance is: " << CurrentClient.AccountBalance << endl;

        }
        else {
            cout << "Withdrawing is cancelled.\n";
        }

    }
    else {
        cout << "Insufficient Balance!\n";
    }
   
}

void QuickWithdrawMenueScreen(vector<stClientData>&vClients)
{
    cout << "=============================================\n";
    cout << "            Quick Withdraw Menue             \n";
    cout << "=============================================\n";
    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "=============================================\n";
    cout << "Account Balance is: " << CurrentClient.AccountBalance << endl;
    PerformQuickWithdrawMenueOption(ReadQuickWithdrawScreenOption(vClients), vClients);
}

bool IsNumberMultipleOf5(int Number)
{
    return Number % 5 == 0;

}

int ReadNormalWithdrawAmount()
{
    int Amount = 0;

    do {
        cout << "Enter an amount multiple of 5's?\n";
        cin >> Amount;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input. Enter a valid number?\n";
            continue;
        }

    } while (!IsNumberMultipleOf5(Amount) || Amount <= 0);

    return Amount;
}

void PerformNormalWithdraw(vector<stClientData>&vClients)
{
    char Confirm = 'y';

    int Amount = ReadNormalWithdrawAmount();

    if (Amount <= CurrentClient.AccountBalance)
    {
        cout << "Are you sure you want to perform this transaction? Y/N?\n";
        cin >> Confirm;

        if (tolower(Confirm) == 'y')
        {
            CurrentClient.AccountBalance -= Amount;
            UpdateClientInVector(vClients, CurrentClient);
            SaveClientDataToFile(ClientFileName, vClients);
            cout << "Done successfully. New balance is: " << CurrentClient.AccountBalance << endl;
            
        }
        else {
            cout << "Withdrawing is cancelled.\n";
        }
    }
    else {
        cout << "Insufficient balance!\n";
    }
}

void NormalWithdrawMenueScreen(vector<stClientData>&vClients)
{
    cout << "============================================\n";
    cout << "           Normal Withdraw Screen           \n";
    cout << "============================================\n";

    PerformNormalWithdraw(vClients);
}

int ReadPositiveNumber()
{
    int Number = 0;

    do {
        cout << "Enter a positive deposit amount?\n";
        cin >> Number;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "Invalid input. Enter a valid number.\n";
            continue;
        }

    } while (Number <= 0);

    return Number;
}

void PerformDeposit(vector<stClientData>&vClients)
{
    char Confirm = 'y';

    int Amount = ReadPositiveNumber();
    cout << "Are you sure you want to perform this transaction? Y/N?\n";
    cin >> Confirm;

    if (tolower(Confirm) == 'y')
    {
        CurrentClient.AccountBalance += Amount;
        UpdateClientInVector(vClients, CurrentClient);
        SaveClientDataToFile(ClientFileName, vClients);
        cout << "Done successfully. New balance is: " << CurrentClient.AccountBalance << endl;
    }
    else {
        cout << "Deposit is cancelled.\n";
    }
}

void DepositScreen(vector<stClientData>&vClients)
{
    cout << "==============================================\n";
    cout << "                Deposit Screen                \n";
    cout << "==============================================\n";

    PerformDeposit(vClients);
}

void BalanceScreen()
{
    cout << "===========================================\n";
    cout << "              Balance Screen               \n";
    cout << "===========================================\n";

    cout << "Account balance is: " << CurrentClient.AccountBalance << endl;
}

void Logout()
{
    CurrentClient = {};
    Login();
}

void PerformMainMenueOption(enMainMenueOptions MainMenueOptions, vector<stClientData>&vClients)
{
    switch (MainMenueOptions)
    {
    case enMainMenueOptions::eQuickWithdraw:
        system("cls");
        QuickWithdrawMenueScreen(vClients);
        GoBackToMainMenue(vClients);
        break;
    case enMainMenueOptions::eNormalWithdraw:
        system("cls");
        NormalWithdrawMenueScreen(vClients);
        GoBackToMainMenue(vClients);
        break;
    case enMainMenueOptions::eDeposit:
        system("cls");
        DepositScreen(vClients);
        GoBackToMainMenue(vClients);
        break;
    case enMainMenueOptions::eCheckBalance:
        system("cls");
        BalanceScreen();
        GoBackToMainMenue(vClients);
        break;
    case enMainMenueOptions::eLogout:
        system("cls");
        Logout();
        break;
    }
}

void MainMenueScreen(vector<stClientData>&vClients)
{
    system("cls");

    cout << "===================================================\n";
    cout << "              ATM Main Menue Screen                \n";
    cout << "===================================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===================================================\n";
 
    PerformMainMenueOption((enMainMenueOptions)ReadMainMenueScreenOption(), vClients);
}

void Login()
{
    vector<stClientData> vClients = LoadDataFromFileToVector(ClientFileName);
    bool LoginFailed = false;
    string AccountNumber = "", PinCode = "";

    do {
        system("cls");

        cout << "--------------------------------------------------\n";
        cout << "                   Login Screen                   \n";
        cout << "--------------------------------------------------\n";

        if (LoginFailed)
        {
            cout << "Invalid Account Number/ Pin Code!\n";
        }

        AccountNumber = ReadAccountNumber();
        PinCode = ReadPinCode();

        LoginFailed = !FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, vClients, CurrentClient);

    } while (LoginFailed);

    MainMenueScreen(vClients);
}

int main()
{
    Login();

    system("pause>0");

    return 0;
}

