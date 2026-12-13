#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <cctype>
#include <variant>
#include <stack>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <functional>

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
    size_t pos=0;
    string normal = str;
    while ((pos =normal.find("**",pos)) != string::npos){
        normal.replace(pos,2,"^");
        pos++;
    }

    while (i < normal.length()){

        if (isspace(normal[i])){
            i++;
            continue;
        }

        if (isdigit(normal[i]) || normal[i]=='.'){
            string numstr="";

            while (i< normal.length() && (isdigit(normal[i]) || normal[i]=='.')){
                numstr+=normal[i];
                i++;
            }
            res.push_back(numstr);
        }

        else {
            string opStr(1, normal[i]); //can also be opStr{str[0]}
            res.push_back(opStr);
            i++;
        }
    }

    return res;

}


//add feature for exponentials (^,**), negation (~,- before any number or right after (), implicit multiplication around ()
vector<token> convertor(const vector<string>& res){
    vector<token> structlist;

    for (const string& item: res){
        token t;

        if (isdigit(static_cast<unsigned char>(item[0])) || item[0]=='.' ){
            int dotCount = count(item.begin(), item.end(), '.');
            if (dotCount > 1 || item == ".") {
                throw invalid_argument("Malformed number: " + item); //eg 5.5.5
            }

            t.kind = tokenkind::number;
            // Check if the number string contains a decimal point '.'
            if (dotCount == 1) {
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

// grouping two diff maps as one example
// struct optrinfo {   
//     int precedence;
//     associate assoc;
//     function<double(double, double)> apply; // Holds the math operation!
// };

// const map<char, optrinfo> operators = {
//     {'+', {1, associate::left,  [](double a, double b) { return a + b; }}},
//     {'-', {1, associate::left,  [](double a, double b) { return a - b; }}},
//     {'*', {2, associate::left,  [](double a, double b) { return a * b; }}},
//     {'/', {2, associate::left,  [](double a, double b) {
//         if (b == 0.0) throw runtime_error("Division by zero.");
//         return a / b;
//     }}},
//     {'^', {3, associate::right, [](double a, double b) { return pow(a, b); }}}
// };


vector<token> to_postfix(vector<token> structlist){
    vector<token> postfix_list;
    stack<token> loot;

    for (size_t i = 0; i < structlist.size(); ++i){
        const token& item = structlist[i];

        if (item.kind == tokenkind::number){
            postfix_list.push_back(item);
        }

        else if (item.kind == tokenkind::leftparen){
            loot.push(item);
        }

        else if (item.kind == tokenkind::optr){
            char currop= get<char>(item.value);

            if ((currop == '/' || currop == '%') 
                 && i + 1 < structlist.size() 
                   && structlist[i + 1].kind == tokenkind::number) {
                double nextVal = holds_alternative<int>(structlist[i + 1].value)
                        ? static_cast<double>(get<int>(structlist[i + 1].value)) : get<double>(structlist[i + 1].value);
                if (nextVal == 0.0) {
                    throw runtime_error("Division by zero.");
                }
            }
            
            while (!loot.empty() && loot.top().kind == tokenkind::optr){
                char topop= get<char>(loot.top().value);
                
                if (precedence.find(currop)==precedence.end()){
                    throw invalid_argument("Unknown Operator");

                }

                const auto& currentinfo = precedence.at(currop);
                const auto& topinfo= precedence.at(topop);

                if (topinfo.precedence > currentinfo.precedence
                    || (topinfo.precedence==currentinfo.precedence
                         && currentinfo.assoc == associate::left)){

                            postfix_list.push_back(loot.top());
                            loot.pop();
                         }
                else {
                    break; //stop poping cuz if condition false meaning precedence of top < curr
                }
                
            } 
            loot.push(item);
        }

        else if (item.kind == tokenkind::rightparen){
            while (!loot.empty() && loot.top().kind != tokenkind::leftparen){
                postfix_list.push_back(loot.top());
                loot.pop(); // pop until right parenthi doesnt meet left parenthi 
            }
            if (loot.empty()){
                throw runtime_error("mismatched paranthesis ')'");
            }
            loot.pop(); //removes leftalone left parenthi
        }
    }

    while (!loot.empty()){
        if (loot.top().kind == tokenkind::leftparen){
            throw runtime_error("unclosed paranthesis '('.");
        }
        postfix_list.push_back(loot.top());
        loot.pop();
    }
     return postfix_list;
}


const map<char, function<double(double, double)>> operations = {
{'+', [](double a, double b) { return a + b; }},
{'-', [](double a, double b) { return a - b; }},
{'*', [](double a, double b) { return a * b; }},
{'/', [](double a, double b) { 
    if (b == 0.0) throw runtime_error("Division by zero.");
    return a / b; 
}},
{'%', [](double a, double b) { 
    if (b == 0.0) throw runtime_error("Modulo by zero.");
    return fmod(a, b); 
}},
{'^', [](double a, double b) { return pow(a, b); }}
};

double evaluate(const vector<token>& postfix_list){
    stack<double> expr;

    for (size_t i=0; i< postfix_list.size();++i){
        const token& item = postfix_list[i];
        if (item.kind == tokenkind::number){
            if (holds_alternative<int>(item.value)){
                expr.push(static_cast<double>(get<int>(item.value)));
            }
            else{
                expr.push(get<double>(item.value));
            }
        }

        else if (item.kind == tokenkind::optr){
            char opr = get<char>(item.value);

            auto f_opr= operations.find(opr);
            if (f_opr == operations.end()){
                throw invalid_argument(" unknown operator");
            }

            if (expr.size()<2){
                throw runtime_error("invalid expression / missing operands");
            }

            double b= expr.top(); expr.pop();
            double a = expr.top(); expr.pop();

            expr.push(f_opr->second(a,b));

        }
    }
    if (expr.size()!=1){
        throw runtime_error("invalid expression / leftover operands");
    }
}

int main () {
    
    try{
        string s="2+5.5+(8-7*5)";
        vector<string> ss= tokenize(s);
        vector<token> tokenss= convertor(ss);
    }

    catch (const exception& e){
        cerr<<"Expression error: "<<e.what()<<endl;
    }
}