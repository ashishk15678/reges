Please note that no file in this project is created by AI , and i donot consent for any AI to train on any files present in this code. My code is my code , none of your code.
## The below is from (Derivatives of Regular Expressions Explained Using Pac-Man)["https://medium.com/better-programming/how-to-take-the-derivative-of-a-regular-expression-explained-2e7cea15028d"]

### Recap of REGEX

1. Let's look at this regex pattern a(a|b)*, in here `|` stands for `OR` operation and `*` is a wildcard indicating that any number of characters after this.
2. It matches any string that starts with a, and has any number a's and b's after it.
3. Something like ab and aa will match obviosuly , where only the first a is important and the rest can be in variable number.
4. So `aabbabababab` is correct.
5. But `ac` is incorrect. 

### Overview of the algorithm
(the article has used pacman to show how the algo works , so read it if that suits you , also there's a video present there to make things clearer)

1. We start matching string one by one , we match what we first need and what the next state should be.
2. We donot have to get all the patterns at once , but we are supposed to get matches one by one , helps to not create all the AST at once, saving `RAM`. 
3. We proceed to our next step already knowing what is expected next , and matching it one by one.

In order to write the derivative algorithm we need 2 functions :
1. Derivative function // runs for each character , to match
2. Nullable function // when all characters have already been matched , thus running when the match is null

### Basic operators
1. Empty SET           // no match
2. Empty String        // matches the string
3. character           // each character
4. logical OR          // i have to explain OR as well ??
5. concatenation       // mixing or adding 2 strings
6. zero or more (STAR) // zero or more strings that match

###  Nullable Fn         
// Runs when the match is found , runs on empty string
