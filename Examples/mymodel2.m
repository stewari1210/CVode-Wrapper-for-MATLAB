function dx = mymodel2(t, x, p, u)
p1 = p(1);
p2 = p(2);
p3 = p(3);
x1 = x(1);
x2 = x(2);
u1 = u(1);

dx(1) = u1 - p1 * x1 + p2 * x2;
dx(2) = p1 * x1 - ((p3/5.0)+ p2) * x2;
dx = dx(:);