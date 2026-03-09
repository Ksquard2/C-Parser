// @component start: lexer
#include <iostream>
#include <fstream>
#include "vector.h"
#define state case
using namespace std;


class lexer { 
    private: 
        int pos;
        string full;
    protected:
        dArray tokens;
        //to avoid making an identifer function for 
        string opstring(char c){
            if(c == '+'){
                return "add-";
            }
            else if(c == '-'){
                return "sub-";
            }
            else if(c == '*'){
                return "mult-";
            }
            else if(c == '/'){
                return "div-";
            }
            else if(c == '='){
                return "equal-";
            }
            return "";
        }
        void lookUp(int place){ //collects the token based on the state transition
            if(place == 1){
                tokens.append("Variable");
            }
            else if(place == 2){
                tokens.append("Number");
            }
            else if(place ==  3){
                if(pos != 0){
                    tokens.append(opstring(full[pos-1])+"op"); //collects the parameters so that we can keep left and right params
                }
                else{
                    throw runtime_error("bad value");
                }
            }
            else{
                string str;
                str+=full[pos-1];
                tokens.append(str);
            }
        }
        //used to verify the state we are in or are going too
        bool isNum(char c){ 
            return c >= '1' && c <= '9';
        }
        bool isAlph(char c){
            c = toupper(c);
            return c >= 'A' && c <= 'Z';
        }
        bool isOper(char c){
            return (c == '-' || c == '*' || c == '+' || c == '/' || c == '=');
        }
        bool isParam(char c){
            return c == ')' || c == '(';
        }
        //programmed non-deterministic finite automaton
        void tokenize(int currState){
            if(full[pos] == ';' || pos == full.length()){ //base case for recursive tokenization if we reach the end of the string or a semi collin
                lookUp(currState);
                cout<<"Successful Lexical Analysis! "<<endl;
                return;
            }
            else{
                switch(currState){
                    state 0:{ //starting state
                        if(isAlph(full[pos])){
                            currState = 1;
                        }
                        else if(isNum(full[pos])){
                            currState = 2;
                        }
                        else if(isParam(full[pos])){
                            currState = 4;
                        }
                        break;
                    }
                    state 1:{ //variable name state
                        if(isOper(full[pos])){
                            lookUp(currState);
                            currState = 3;
                        }
                        else if(isParam(full[pos])){
                            lookUp(currState);
                            currState = 4;
                        }
                        break;
                    }
                    state 2:{ //numbner state
                        if(isOper(full[pos])){
                            lookUp(currState);
                            currState = 3;
                        }
                        else if(isParam(full[pos])){
                            lookUp(currState);
                            currState = 4;
                        }
                        break;
                    }  
                    state 3:{ //operator state
                        if(isAlph(full[pos])){
                            lookUp(currState);
                            currState = 1;
                        }
                        else if(isNum(full[pos])){
                            lookUp(currState);
                            currState = 2;
                        }
                        else if(isParam(full[pos])){
                            lookUp(currState);
                            currState = 4;
                        }
                        else{
                            cout<<"Error ";
                            return;
                        }
                        break;
                    }
                    state 4:{//parenthesis state
               
                        if(isAlph(full[pos])){
                            lookUp(currState);
                            currState = 1;
                        }
                        else if(isNum(full[pos])){
                            lookUp(currState);
                            currState = 2;
                        }
                        break;
                    }
                }
            }
            pos++;
            tokenize(currState);
        }
        lexer(string str){  //intakes a string to runthrough the states of a DFA
            for(int i = 0;i < str.length();i++){    //removes the states
                if(str[i] != ' '){ 
                    full+=str[i];
                }
            }
            pos = 0;
            tokenize(0);
        }
};
// @component end: lexer
// @component start: parser
/*
<expr> 
*/

class parser: public lexer{ //using inheritance to access dynamic array of tokens
    private:
        ofstream out;
        int position;
    public:
    //sends expression string to lexer to be tokenized
    parser(string full):lexer(full){
        tokens.print();
        position = 0;
        out.open("output.txt",ios::app);
        out<<"Left derivation for "<<full<<endl;
    }

    string currToken(){
        if(tokens.length() == position){
            return "EOF";
        }
        return tokens[position];
    }

    void consume(string expectedType){
        if(expectedType == currToken()){
            position++;
        }
        else{
            throw runtime_error("bad value!");
        }
    }

    //recursive decent
    void parseExpr(){                      
        out<<"Enter <expr>"<<endl;                           
        parseSub();                                          // pass to subtract non-terminal
        if(currToken() == "add-op"){                         //if the given operator is found                     
            consume("add-op");                               
            out<<"Next token is at position "+to_string(position)+" Next lexeme is add-op"<<endl; //prints out operator terminals
            parseExpr();                                     // recursively parse the right side as a full <expr>
        }
    }

    void parseSub(){
        out<<"Enter <sub>"<<endl;
        parseMult();                                        // pass to multiplication non-terminal
        if(currToken() == "sub-op"){                        
            consume("sub-op");
            out<<"Next token is at position "+to_string(position)+" Next lexeme is sub-op"<<endl;
            parseExpr();                                 
        }
    }

    void parseMult(){
        out<<"Enter <mult>"<<endl;
        parseDiv();                                         // pass to division non-terminal
        if(currToken() == "mult-op"){                    
            consume("mult-op");
            out<<"Next token is at position "+to_string(position)+" Next lexeme is mult-op"<<endl;
            parseExpr();
        }
    }

    void parseDiv(){
        out<<"Enter <div>"<<endl;
        parseEq();                                          // pass to equal non-terminal
        if(currToken() == "div-op"){                  
            consume("div-op");
            out<<"Next token is at position "+to_string(position)+" Next lexeme is div-op"<<endl;
            parseExpr();
        }
    }

    void parseEq(){
        out<<"Enter <eq>"<<endl;
        parseFactor();                                      //pass to term factor non-terminal
        if(currToken() == "equal-op"){                      
            consume("equal-op");
            out<<"Next token is at position "+to_string(position)+" Next lexeme is equal-op"<<endl;
            parseExpr();
        }
    }

    
    void parseFactor(){
        

        if(currToken() == "("){ 
            // uses the stack within recursion to make simulate the NPDA to handle the parenthesis
            // because the closing parenthesis are a pumpable part of these expression dependent on
            // the open parenthesis                      
            consume("(");
            out<<"Next token is at position "+to_string(position)+" is ("<<endl;
            parseExpr();
            consume(")");
            out<<"Next token is at position "+to_string(position)+" is )"<<endl;
        }
        else if(currToken() == "Number"){                    // prints numeric terminal
            consume("Number");
            out<<"Next token is at position "+to_string(position)+" Next lexeme is number"<<endl;
        }
        else if(currToken() == "Variable"){                  // prints identifer terminal
            consume("Variable");
            out<<"Next token is at position "+to_string(position)+" Next lexeme is variable"<<endl;
        }
        else{
            // Anything else is a syntax error at factor level
            throw runtime_error("bad value!");
        }
    }

    void parse() {
        parseExpr();
        // Hard stop if extra tokens remain after a complete expression
        if (currToken() != "EOF") {
            throw runtime_error("Syntax error: extra tokens at end (got '" + currToken() + "')");
        }
        cout << "Successful Syntax Analysis!" << endl; 
        out<<endl;
    }   
};
// @component end: parser