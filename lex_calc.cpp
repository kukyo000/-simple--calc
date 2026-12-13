#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <cctype>
#include <variant>
#include <stack>

using namespace std;


enum class tokenkind {
    number,
    optr,
    rightparen,
    leftparen,

};

struct token {
    tokenkind kind; //stores the kind of token 
    variant<int, double, char> value; //stores the value 

};

//function for converting inputed string to single chars such as hello becomes h e l l o 
vector<string> tokenize(const string& str){
    vector<string> res;
    int i = 0;

    while (i < str.length()){

        if (isspace(str[i])){
            i++;
            continue;
        }

        if (isdigit(str[i])){
            string numstr="";

            while (i< str.length() && (isdigit(str[i]) || str[i]=='.')){
                numstr+=str[i];
                i++;
            }
            res.push_back(numstr);
        }

        else {
            string opStr(1, str[i]); //can also be opStr{str[0]}
            res.push_back(opStr);
            i++;
        }
    }

    return res;

}

vector<token> convertor(const vector<string>& res){
    vector<token> structlist;

    for (const string& item: res){
        token t;

        if (isdigit(static_cast<unsigned char>(item[0])) || item[0]=='.' ){
            t.kind = tokenkind::number;
            // Check if the number string contains a decimal point '.'
            if (item.find('.') != string::npos) {
                t.value = stod(item); 
            } else {
                t.value = stoi(item); 
            }
        }

        else if (static_cast<unsigned char>(item[0]) == '(')
        {  
           t.kind= tokenkind::leftparen;
           t.value= item[0];
        }

        else if (static_cast<unsigned char>(item[0]) == ')')
        {  
           t.kind= tokenkind::rightparen;
           t.value= item[0];
        }

        else {
            t.kind= tokenkind::optr;
            t.value=item[0];
        }

        structlist.push_back(t);
    }

    return structlist;

}    

enum class associate{
    left,
    right,
};

struct optrinfo{
    int precedence;
    associate assoc;
};

const map<char, optrinfo> precedence = {

{'+', {1, associate::left}},
{'-', {1, associate::left}},
{'*', {2, associate::left}},
{'/', {2, associate::left}},
{'%', {2, associate::left}},
{'^', {3, associate::right}},
{'~', {4, associate::right}}  // Internal symbol for unary minus (e.g., -5)

};

vector<token> to_postfix(vector<token> structlist){
    vector<token> postfix_list;
    stack<token> loot;

}

int main () {
    
    string s="2+5.5";
    vector<string> ss= tokenize(s);
    vector<token> tokens= convertor(ss);

    for (const token& item : tokens) {
        if (item.kind == tokenkind::number) {
            if (std::holds_alternative<int>(item.value)) {
                std::cout << std::get<int>(item.value) << '\n';
            } else {
                std::cout << std::get<double>(item.value) << '\n';
            }
        } else {
            std::cout << std::get<char>(item.value) << '\n';
        }
    }
}