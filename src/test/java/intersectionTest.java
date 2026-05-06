import static org.junit.jupiter.api.Assertions.assertEquals;

import Records.Txsg;
import java.util.*;
import org.junit.jupiter.api.Test;

public class intersectionTest {

    public Intersection intersection;

    @Test
    public void testEmptyIntersection() {
        List<Txsg> roads = new ArrayList<>();
        List<Txsg> rail = new ArrayList<>();

        intersection = new Intersection(roads, rail);

        assert intersection.getIntersectionPoints().isEmpty();
    }

    @Test
    public void testIntersection() {
        List<Txsg> roads = testData.ROADS;
        List<Txsg> rail = testData.RAIL;

        intersection = new Intersection(roads, rail);

        assertEquals(1, intersection.getIntersectionPoints().size());
    }
}
