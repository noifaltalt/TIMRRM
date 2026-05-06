package app.Records;

public record Txsg(Point startpoint, Point endpoint){
    
    public Txsg(Point startpoint, Point endpoint){
        this.startpoint = startpoint;
        this.endpoint = endpoint;
    }
}