class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<int> st; //taken the data type of the elements as int because we will only be pushing the operands or resulting value to the stack.

        for(auto& token : tokens){

            /* || operator helps in reducing code 
                Observe I could have used if elseif
                but the following two lines are same:
                int rightOper = st.top(); st.pop();
                int leftOper = st.top(); st.pop();
                for all the four operators.
            */
            if(token == "+" || token == "-" || token == "*" || token == "/"){
                int rightOper = st.top(); st.pop();
                int leftOper = st.top(); st.pop();

                // token[0] rather than of just token because switch statement does not support string
                switch(token[0]){
                    case '+':
                        st.push(leftOper + rightOper);
                        break;
                    case '-':
                        st.push(leftOper - rightOper);
                        break;
                    case '*':
                        st.push(leftOper * rightOper);
                        break;
                    case '/':
                        st.push(leftOper / rightOper);
                        break;
                }
            }
            else{
                st.push(stoi(token));
            }
        }

        return st.top();
    }
};
