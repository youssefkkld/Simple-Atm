
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
const string ClientsFileName = "Clients.txt";
void ShowMainMenue();
void LogIn();
void ShowQuickWithdraw();
void ShowNormalWithdraw();
struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;
};
sClient CurrentClient;
enum enMainMenueOptions { eWithdrawFast = 1, eWithdraw = 2, eDeposit = 3, eCheckBalance = 4, eLogout = 5 };
vector<string> SplitString(string S1, string Delim)
{

    vector<string> vString;

    short pos = 0;
    string sWord; // define a string variable  

    // use find() function to get the position of the delimiters  
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word   
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }

    return vString;

}
sClient ConvertLinetoRecordClient(string Line, string Seperator = "#//#")
{

    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);//cast string to double


    return Client;

}
string ConvertRecordToLineClient(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;

}
void GoToBackToMainMenue()
{
    system("pause to go back Main Menue");
    ShowMainMenue();
}
vector <sClient> LoadCleintsDataFromFile(string FileName)
{

    vector <sClient> vClients;

    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {

        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLinetoRecordClient(Line);

            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return vClients;

}
vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sClient C : vClients)
        {

            if (C.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLineClient(C);
                MyFile << DataLine << endl;

            }

        }

        MyFile.close();

    }

    return vClients;

}
string ReadAccountNumber()
{
    string AccountNumber;
    cout << "Enter Account Number\n";
    cin >> AccountNumber;
    return AccountNumber;
}
string ReadPinCode()
{
    string PinCode;
    cout << "Enter PineCode\n";
    cin >> PinCode;
    return PinCode;
}
void ShowDepositScreen()
{

}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{


    char Answer = 'n';


    cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {

        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;
                SaveCleintsDataToFile(ClientsFileName, vClients);
                cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance<<endl;

                return true;
            }

        }


        return false;
    }

}
short ReadChoiceQuickWithDraw()
{
    short Choice = 0;
    while (Choice < 1 || Choice>9)
    {
        cout << "Choose what do you want to do? [1 to 8]?";
        cin >> Choice;
    }

    return Choice;
}
short GetQuickWithDrawAmount(short Choice)
{
    switch (Choice)
    {
    case 1:
        return 20;
      

    case 2:
        return 50;
        

    case 3:
        return 100;

    case 4:
        return 200;
       

    case 5:
        return 400;

    case 6:
        return 600;

    case 7:
        return 800;

    case 8:
        return 1000;
    }
}
void PerformChoicQuickWithDraw(short Choice)
{
    if (Choice == 9)
        return;
    short WithDrawBalance = GetQuickWithDrawAmount(Choice);
    if (WithDrawBalance > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance, make anthor choice.\n";
        cout << "Press anykey to continue...";
        system("pause");
        ShowQuickWithdraw();
    }
    else
    {
        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance * -1, vClients);
        CurrentClient.AccountBalance -= WithDrawBalance;
    }
}
void ShowQuickWithdraw()
{
    cout << "=======================================\n";
    cout << "            Quick Withdraw\n";
    cout << "=======================================\n";
    cout << "      [1]20          [2]50\n";
    cout << "      [3]100         [4]200\n";
    cout << "      [5]400         [6]600\n";
    cout << "      [7]800         [8]1000\n";
    cout << "      [9]Exit\n";
    cout << "=======================================\n";
    cout << "Your Balance is " << CurrentClient.AccountBalance << endl;
    PerformChoicQuickWithDraw(ReadChoiceQuickWithDraw());
}
int ReadWithdrawAmount()
{
    int Amount;
    do
    {
        
        cout << "\nEnter an amount multiple of 5's ?";
        cin >> Amount;

    } while (Amount % 5 != 0);
    return Amount;
}
void PerformNormalWithdrawOption()
{
    short WithDrawBalance = ReadWithdrawAmount();
    if (WithDrawBalance > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance, make anthor choice.\n";
        cout << "Press anykey to continue...";
        system("pause");
        ShowNormalWithdraw();
    }

        vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
        DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance * -1, vClients);
        CurrentClient.AccountBalance -= WithDrawBalance;

}
void ShowNormalWithdraw()
{
    cout << "=====================================\n";
    cout << "            Quick Withdraw\n";
    cout << "=====================================\n";
    PerformNormalWithdrawOption();
}
enMainMenueOptions ReadChoiceMainMenue()
{
    short Choice;
    cout << "Choose what do you want to do? [1 to 5]?";
    cin >> Choice;
    return (enMainMenueOptions) Choice;
}
double ReadDepositAmount()
{
    double Amount;
    cout << "Enter apositive Deposit Amount? ";
    cin >> Amount;
    while (Amount<=0)
    {
        cout << "Enter apositive Deposit Amount? ";
        cin >> Amount;
    }
    return Amount;
}
void PerformDepositOption()
{
    double WithDrawBalance = ReadDepositAmount();
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithDrawBalance , vClients);
    CurrentClient.AccountBalance += WithDrawBalance;

}
void showDepositScreen()
{
    cout << "=====================================\n";
    cout << "            Deposit Screen\n";
    cout << "=====================================\n";


}
void showCheckBalanceScreen()
{
    cout << "=====================================\n";
    cout << "            Check Balance Screen\n";
    cout << "=====================================\n";
    cout << "Your Balance is " << CurrentClient.AccountBalance << endl;
}

void PerformChoiceMainMenue(enMainMenueOptions MainMenueOptions)
{
    switch (MainMenueOptions)
    {
    case enMainMenueOptions::eWithdrawFast:
        system("cls");
        ShowQuickWithdraw();
        
        GoToBackToMainMenue();
        break;
    case enMainMenueOptions::eWithdraw:
        system("cls");
        ShowNormalWithdraw();
        GoToBackToMainMenue();
        break;
    case enMainMenueOptions::eDeposit:
        system("cls");
        showDepositScreen();
        GoToBackToMainMenue();
        break;
    case enMainMenueOptions::eCheckBalance:
        system("cls");
        showCheckBalanceScreen();
        GoToBackToMainMenue();
        break;
    case enMainMenueOptions::eLogout:
        system("cls");
        LogIn();
        break;
    }
}
void ShowMainMenue()
{
    system("cls");
    cout << "====================================\n";
    cout << "           Atm Main Menue Screen\n";
    cout << "\n====================================\n";
    cout << "      [1] Quick Withdraw\n";
    cout << "      [2] Withdraw\n";
    cout << "      [3] Deposit\n";
    cout << "      [4] Check Balance\n";
    cout << "      [5] Logout";
    cout << "\n====================================\n";
    PerformChoiceMainMenue(ReadChoiceMainMenue());
}

bool FindAccountNumberAndPinCode(string AccountNumber, string PinCode, sClient &Client)
{
    vector <sClient>  vClients = LoadCleintsDataFromFile(ClientsFileName);
    for (sClient C :vClients)
    {
        if (C.AccountNumber==AccountNumber&&C.PinCode==PinCode)
        {
            Client = C;
            return true;
        }
    }
    return false;

}
bool LoadClientInfo(string AccountNumber, string PinCode)
{
    if (FindAccountNumberAndPinCode(AccountNumber,PinCode,CurrentClient))
    {
       return true;
    }
    else
       return false;

}
void LogIn()
{

    bool FaildLogin = false;
    string AccountNumber, PinCode;
    do
    {
        system("cls");
        cout << "---------------------------\n";
        cout << "       Login Screen\n";
        cout << "---------------------------\n";
        if (FaildLogin)
        {
            cout << "Invalid AccountNumber/Pincode\n";
        }
        AccountNumber = ReadAccountNumber();
        PinCode = ReadPinCode();
        FaildLogin = !LoadClientInfo(AccountNumber, PinCode);
    } while (FaildLogin);
    ShowMainMenue();
}
int main()
{
    LogIn();
}