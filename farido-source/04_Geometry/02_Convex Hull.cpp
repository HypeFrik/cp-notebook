typedef double
TD;                // for precision shits
namespace GEOM {
  typedef pair<TD, TD>
  Pt;        // vector and points
  const TD EPS = 1e-9;
  const TD maxD = 1e9;
  TD cross(Pt a, Pt b, Pt c) {    // right hand rule
    TD v1 = a.fi - c.fi;          // (a-c) X (b-c)
    TD v2 = a.se - c.se;
    TD u1 = b.fi - c.fi;
    TD u2 = b.se - c.se;
    return v1 * u2 - v2 * u1;
  }
  TD cross(Pt a, Pt b) {          // a X b
    return a.fi * b.se - a.se * b.fi;
  }
  TD dot(Pt a, Pt b, Pt c) {      // (a-c) . (b-c)
    TD v1 = a.fi - c.fi;
    TD v2 = a.se - c.se;
    TD u1 = b.fi - c.fi;
    TD u2 = b.se - c.se;
    return v1 * u1 + v2 * u2;
  }
  TD dot(Pt a, Pt b) {            // a . b
    return a.fi * b.fi + a.se * b.se;
  }
  TD dist(Pt a, Pt b) {
    return sqrt((a.fi - b.fi) * (a.fi - b.fi) +
                (a.se - b.se) * (a.se - b.se));
  }
  TD shoelaceX2(vector<Pt>& convHull) {
    TD ret = 0;
    for(int i = 0, n = convHull.size(); i < n; i++)
      ret += cross(convHull[i], convHull[(i + 1) % n]);
    return ret;
  }
  vector<Pt> createConvexHull(vector<Pt>& points) {
    sort(points.begin(), points.end());
    vector<Pt> ret;
    for(int i = 0; i < points.size(); i++) {
      while(ret.size() > 1 && cross(points[i],
                                    ret[ret.size() - 1], ret[ret.size() - 2]) < -EPS)
        ret.pop_back();
      ret.push_back(points[i]);
    }
    for(int i = points.size() - 2, sz = ret.size();
        i >= 0; i--) {
      while(ret.size() > sz && cross(points[i],
                                     ret[ret.size() - 1], ret[ret.size() - 2]) < -EPS)
        ret.pop_back();
      if(i == 0)
        break;
      ret.push_back(points[i]);
    }
    return ret;
  }
  bool isInside(Pt pv, vector<Pt>& x) {
    //using winding number
    int n = x.size(), wn = 0;
    x.push_back(x[0]);
    for(int i = 0; i < n; ++i) {
      if(((x[i + 1].fi <= pv.fi && x[i].fi >= pv.fi) ||
          (x[i + 1].fi >= pv.fi && x[i].fi <= pv.fi)) &&
          ((x[i + 1].se <= pv.se && x[i].se >= pv.se) ||
           (x[i + 1].se >= pv.se && x[i].se <= pv.se))) {
        if(cross(x[i], x[i + 1], pv) == 0) {
          x.pop_back();
          return true;
        }
      }
    }
    for(int i = 0; i < n; ++i) {
      if(x[i].se <= pv.se) {
        if(x[i + 1].se > pv.se
            && cross(x[i], x[i + 1], pv) > 0)
          ++wn;
      } else if(x[i + 1].se <= pv.se
                && cross(x[i], x[i + 1], pv) < 0)
        --wn;
    }
    x.pop_back();
    return wn != 0;
  }
}