package app;

import app.Records.Point;
import app.Records.Txsg;
import java.util.List;

public class NetworkData {

    public static final List<Txsg> ROADS = List.of(
        new Txsg(new Point(-2.07, 1607.25), new Point(1703.62, 1504)),
        new Txsg(new Point(1703.62, 1504), new Point(2003.04, 1393.87)),
        new Txsg(new Point(1782.77, 0), new Point(1658.87, 234.03)),
        new Txsg(new Point(1658.87, 234.03), new Point(2003.04, 1393.87)),
        new Txsg(new Point(2003.04, 1393.87), new Point(1982.39, 2144.15)),
        new Txsg(new Point(1982.39, 2144.15), new Point(2009.94, 2305.9)),
        new Txsg(new Point(2009.94, 2305.9), new Point(2099.41, 2539.94)),
        new Txsg(new Point(2099.41, 2539.94), new Point(2354.09, 2856.57)),
        new Txsg(new Point(2354.09, 2856.57), new Point(2601.89, 3110)),
        new Txsg(new Point(254.68, 2219.86), new Point(392.35, 2168.24)),
        new Txsg(new Point(392.35, 2168.24), new Point(578.2, 2212.98)),
        new Txsg(new Point(578.2, 2212.98), new Point(881.06, 2247.4)),
        new Txsg(new Point(881.06, 2247.4), new Point(1087.56, 2240.51)),
        new Txsg(new Point(1087.56, 2240.51), new Point(1982.39, 2144.15)),
        new Txsg(new Point(1982.39, 2144.15), new Point(2832.48, 1934.21)),
        new Txsg(new Point(2832.48, 1934.21), new Point(3008, 1899.79)),
        new Txsg(new Point(2742.99, 0), new Point(2832.48, 1934.21)),
        new Txsg(new Point(2832.48, 1934.21), new Point(2987.35, 2267.43)),
        new Txsg(new Point(1094.44, 0), new Point(1792.34, 2164.61)),
        new Txsg(new Point(1900.37, 2152.98), new Point(2009.94, 2588.12)),
        new Txsg(new Point(2009.94, 2588.12), new Point(1841.28, 2718.9)),
        new Txsg(new Point(1841.28, 2718.9), new Point(1731.15, 2987.35)),
        new Txsg(new Point(1731.15, 2987.35), new Point(1686.41, 3112.81)),
        new Txsg(new Point(0, 850.78), new Point(458.85, 898.58)),
        new Txsg(new Point(458.85, 898.58), new Point(889.02, 1182.17)),
        new Txsg(new Point(889.02, 1182.17), new Point(1077.02, 1669.69)),
        new Txsg(new Point(1077.02, 1669.69), new Point(1268.2, 2291.05)),
        new Txsg(new Point(1268.2, 2291.05), new Point(1242.71, 2418.51)),
        new Txsg(new Point(1242.71, 2418.51), new Point(1153.49, 2517.29)),
        new Txsg(new Point(1153.49, 2517.29), new Point(1045.15, 2593.76)),
        new Txsg(new Point(1045.15, 2593.76), new Point(1118.44, 3110))
    );

    public static final List<Txsg> RAIL = List.of(
        new Txsg(new Point(1414.52, -6.14), new Point(1853.33, 1448.93)),
        new Txsg(new Point(1853.33, 1448.93), new Point(1941.09, 2148.1)),
        new Txsg(new Point(1941.09, 2148.1), new Point(2082.06, 2674.2)),
        new Txsg(new Point(2082.06, 2674.2), new Point(2443.57, 3110))
    );
}
