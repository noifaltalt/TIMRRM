package app.Records;

public record Point(double lat, double lon){
    
    public Point(double lat, double lon){
        this.lat = lat;
        this.lon = lon;
    }
}