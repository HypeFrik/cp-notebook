// Use if precision error
// Check first if the two lines are not parallel

// For line ax + by + c = 0:
// if a == 0: P = (0, c/b), Q = (1, c/b)
// if b == 0: P = (c/a, 0), Q = (c/a, 1)
// if c == 0: P = (0, 0),   Q = (1, -a/b)
// else:      P = (0, c/b), Q = (c/a, 0)

Point<Z> intersect(Line<Z> A, Line<Z> B) { // O(1)
    Z qa = (A.Q-A.P) * (B.Q-B.P);
    Z qb = (A.Q-A.P) * (A.Q-B.P);
    if (qa == 0 && qb == 0) return B.P;
    else return B.P + (qb / qa) * (B.Q - B.P);
} 