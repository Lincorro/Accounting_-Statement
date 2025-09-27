/*Что нужно сделать
В одном из прошлых заданий вы уже создавали программу для чтения и анализа ведомости выплат. 
Теперь попробуйте создать простую программу для записи в эту ведомость.

Формат ведомости прежний: 

Сначала идёт имя и фамилия получателя денежных средств, далее — дата выдачи в формате ДД.ММ.ГГГГ. 
Запись завершает сумма выплаты в рублях. 
Данные разделяются между собой пробелами. 
В конце каждой записи должен быть расположен перевод строки.
При старте программы пользователь последовательно вводит данные для новой записи, которые затем записываются в файл в текстовом режиме. 
Программа должна добавлять новые записи в конец файла, не удаляя его текущее содержимое.*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;


bool chek_correct_string(string a) {
    for (size_t i = 0; i < a.length()-1; i++)
    {
        if(!((a[i] >= 'a' && a[i] <= 'z') || (a[i] >= 'A' && a[i] <= 'Z'))){
            return false;
        }
    }
    return true;

}

bool chek_date_string(string num) {
    size_t firstDot = num.find('.');
    size_t secondDot = num.find('.', firstDot + 1);

    if (firstDot == string::npos || secondDot == string::npos) {
        return false;
    }

    int day = stoi(num.substr(0, firstDot));
    int month = stoi(num.substr(firstDot + 1, secondDot - firstDot - 1));
    int year = stoi(num.substr(secondDot + 1));

    if ((day > 0 && day <= 31) && (month > 0 && month <= 12) && (year > 0)) {
        return true;
    }
    return false;
}


int main()
{
    short count = 0;
    bool correct = false;

    vector<string> correct_vec;

    while (true)
    {

        string input_information;




        if (count == 0)
        {
            cout << "Input firstname name: ";
        }
        else if (count == 1)
        {
            cout << "Input second name: ";
        }
        else if (count == 2)
        {
            cout << "Input date: ";

        }
        cin >> input_information;


        if (input_information.size() <= 0)
        {
            cout << "Incorrect input information, TRY AGANE\n";
            correct_vec.clear();
            input_information.clear();
        }
        else
        {
            if ((count == 0 || count == 1))
            {
                if (chek_correct_string(input_information)) {
                    correct_vec.push_back(input_information);
                    correct_vec.push_back(" ");
                    count++;
                }
                else {
                    cout << "Incorrect input information, TRY AGANE\n";
                    correct_vec.clear();
                    count = 0;
                }
                input_information.clear();
            }
            else if (count == 2) {
                if (chek_date_string(input_information)) {
                    correct_vec.push_back(input_information);
                    ofstream salary("pay_salary.txt", ios::out | ios::app);
                    for (size_t i = 0; i < correct_vec.size(); i++)
                        salary << correct_vec[i];
                    salary << "\n";
                    correct_vec.clear();
                    salary.close();
                    count = 0;
                }
                else {
                    cout << "Incorrect input information, TRY AGANE\n";
                    correct_vec.clear();
                    count = 0;
                }
                input_information.clear();
            }

        }
    }
}
