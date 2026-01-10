#include <iostream>
#include <assert.h>

// x
// \x.x
// (x x)
// (f x)
//
// (\x.x) a => a
// 

enum Expr_kind{
    EXPR_VAR,
    EXPR_FUNC,
    EXPR_APP,
};

struct Expr {
    Expr_kind kind;
    union {
        const char* var;
        struct fun {
            const char* arg;
            Expr* body;
        }fun;
        struct app {
            Expr* lhs;
            Expr* rhs;
        }app;
    }as;
};

Expr* var(const char* name) {
    Expr* expr = new Expr;
    assert(expr != nullptr);
    expr->kind = EXPR_VAR;
    expr->as.var = strdup(name);
    return expr;
}

Expr* func(const char* arg, Expr* body) {
    Expr* expr = new Expr;
    assert(expr != nullptr);
    expr->kind = EXPR_FUNC;
    expr->as.fun.body = body;
    expr->as.fun.arg = strdup(arg);
    return expr;
}

Expr* app(Expr* lhs, Expr* rhs) {
    Expr* expr = new Expr;
    assert(expr != nullptr);
    expr->kind = EXPR_APP;
    expr->as.app.lhs = lhs;
    expr->as.app.rhs = rhs;
    return expr;
}

void expr_printer(Expr* expr, std::string& out) {
    
    switch (expr->kind)
    {
    case EXPR_VAR:
        out.append(expr->as.var);
        break;
    case EXPR_FUNC:
        out.append("(\\");
        out.append(expr->as.fun.arg);
        out.append(".");
        expr_printer(expr->as.fun.body, out);
        out.append(")");
        break;
    case EXPR_APP:
        out.append("(");
        expr_printer(expr->as.app.lhs, out);
        out.append(" ");
        expr_printer(expr->as.app.rhs, out);
        out.append(")");
        break;
    default:
        break;
    }
}

Expr* eval(Expr* expr) {
    switch (expr->kind)
    {
    case EXPR_VAR:
        return expr;
        break;
    case EXPR_FUNC:
        return expr;
        break;
    case EXPR_APP:
        switch (expr->as.app.lhs->kind)
        {
        case EXPR_VAR:
            expr->as.app.rhs = eval(expr->as.app.rhs);
        default:
            break;
        }
        break;
    default:
        break;
    }
}

int multiply(int a, int b) {
    // <-- You can change this function while debugging!
    return 3 * b;
}

int main() {
    Expr* True = func("then", func("else", var("then")));
    Expr* False = func("then", func("else", var("else")));
    std::string out;
    std::string out2;
    expr_printer(True, out);
    expr_printer(False, out2);
    //expr2->as.var = "120";
    //_asm("int3");
    std::cout << "True: " << out << std::endl;
    std::cout << "False: " << out2 << std::endl;
}