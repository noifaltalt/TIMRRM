import Records.Point;
import Records.Txsg;
import java.util.ArrayList;
import java.util.List;

public class Intersection {

    private List<Point> intersectionPoints;

    public Intersection(List<Txsg> roads, List<Txsg> rail) {
        intersectionPoints = intersections(roads, rail);
    }

    /*
    intersections: Network Network -> List<Point>
    Compute the points of intersection between the ROAD and RAIL networks
    Recusively goes through each element in the list to test
    Answers a list of zero or one element.
    */
    public List<Point> intersections(List<Txsg> roads, List<Txsg> rail) {
        if (roads.isEmpty()) {
            return new ArrayList<>();
        }

        Txsg roadSeg = roads.get(0);
        List<Txsg> rest = roads.subList(1, roads.size());

        List<Point> result = new ArrayList<>();
        result.addAll(intersectOneSegment(roadSeg, rail));
        result.addAll(intersections(rest, rail));

        return result;
    }

    /*
    intersectOneSegment: Txsg List<Txsg> -> List<Point>
    Compute the points of intersection between a road segment and a list of rail segments
    Answers a list of zero or one element.
    */
    public List<Point> intersectOneSegment(Txsg roadSeg, List<Txsg> rail) {
        if (rail.isEmpty()) {
            return new ArrayList<>();
        }

        Txsg railSeg = rail.get(0);
        List<Txsg> rest = rail.subList(1, rail.size());

        List<Point> result = new ArrayList<>();
        result.addAll(intersectTwoSegment(roadSeg, railSeg));
        result.addAll(intersectOneSegment(roadSeg, rest));

        return result;
    }

    /*
    intersectTwoSegment: Txsg Txsg -> List<Point>
    Compute the points of intersection between two road segments
    Answers a list of zero or one element.
    */
    public List<Point> intersectTwoSegment(Txsg roadSeg, Txsg railSeg) {
        return computeIntersection(
            roadSeg.startpoint(),
            roadSeg.endpoint(),
            railSeg.startpoint(),
            railSeg.endpoint()
        );
    }

    /*
    computeIntersection : Point Point Point Point -> ListOf<Point>
    Computes the point of intersection defined by the two line segments
    p--p2 and q--q2, if there is one. Answers a list of zero or one element.
    */
    public List<Point> computeIntersection(
        Point roadStart,
        Point roadEnd,
        Point railStart,
        Point railEnd
    ) {
        double rx = roadEnd.lat() - roadStart.lat();
        double ry = roadEnd.lon() - roadStart.lon();

        double sx = railEnd.lat() - railStart.lat();
        double sy = railEnd.lon() - railStart.lon();

        List<Point> result = new ArrayList<>();

        double parallel = (rx * sy) - (ry * sx);

        if (parallel == 0) {
            return new ArrayList<>();
        } else {
            double q_px = railStart.lon() - roadStart.lon();
            double q_py = railStart.lat() - roadStart.lat();

            double t = ((q_px * sy) - (q_py * sx)) / parallel;
            double u = ((q_px * ry) - (q_py * rx)) / parallel;

            if (t >= 0 && t <= 1 && u >= 0 && u <= 1) {
                double lat = roadStart.lat() + t * rx;
                double lon = roadStart.lon() + t * ry;

                Point point = new Point(lat, lon);
                result.add(point);
            }
        }

        return result;
    }

    public List<Point> getIntersectionPoints() {
        return intersectionPoints;
    }
}
