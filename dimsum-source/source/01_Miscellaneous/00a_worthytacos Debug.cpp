#define debug(...) logger(#__VA_ARGS__, __VA_ARGS__)
template <typename... Args>
void logger(string vars, Args &&...values) {
    cout << "[ " << vars << " = "; string delim = "";
    (..., (cout << delim << values, delim = ", "));
    cout << " ]\n";
}