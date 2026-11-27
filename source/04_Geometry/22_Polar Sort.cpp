// O: origin
const auto cross = [&](const Point& a, const Point& b) -> ll {
    ll ax = a.x - O.x, ay = a.y - O.y;
    ll bx = b.x - O.x, by = b.y - O.y;
    return ax * by - ay * bx;
};
const auto up = [&](const Point& p) -> bool { // determines if point is in the upper half/not
    ll x = p.x - O.x, y = p.y - O.y;
    return y > 0 || (y == 0 && x >= 0);
};
const auto sort_cw = [&](const Point& a, const Point& b) -> bool {
    if (up(a) != up(b)) return up(a) > up(b); // ccw: up(a) < up(b)
    auto c = cross(a, b);
    if (c != 0) return c < 0; // ccw: c > 0
    // if tied return closest point to origin
    return getDist(a, O) < getDist(b, O);
};