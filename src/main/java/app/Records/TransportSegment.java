package app.Records;


public record TransportSegment(Txsg start, Txsg end){
    
    public TransportSegment(Txsg start, Txsg end){
        this.start = start;
        this.end = end;
    }
}