#lang racket
(module+ test (require rackunit))
(provide ROADS RAIL)
(provide intersections)
(provide struct-out point)

;; This program retrieves number of intersections between two networks
;; An intersection is described as the point where two Transport Segments overlap (this probably needs to go later)

;; A Point represents a set of coordinates represented by:
;;       - the latitude, a Number
;;       - the longitude, a Number
(define-struct point (lat lon))

;; Examples:
;; Following example declaration names are street names
(define ARDEALULUI (make-point 45.731817 21.180727))
(define ENRICBADER (make-point 45.764814 21.240265))
(define GHEORGHEADAM (make-point 45.772200 21.260135))
(define GIROC (make-point 45.772460 21.265995))

;; A Transport Segment (TxSg) is formed by two points (considered a start point and an end point) and forms a piece
;; of a transport network, formed by:
;;       - startpoint, the starting coordinates, a Point
;;       - endpoint, the endpoint coordinates of the current tranpsport segment, a Point
(define-struct txsg (startpoint endpoint))

;; Examples
(define ARDBAD (make-txsg ((make-point 45.731817 21.180727) (make-point 45.764814 21.240265))))
(define GHEGIR (make-txsg ((make-point 45.772200 21.260135) (make-point 45.772460 21.265995))))

;; A Network is a ListOf<TxSg> (transport segments), representing a transport network, comprising of two elements
;;        - '(), the empty set
;;        -  (cons x ListOf<TxSg>), list of transport semgments
(define-struct line-segment (start end))


;; Examples
;; (define ROADNETWORK (list ARDBAD GHEGIR))
;; (define ROADNETWORK (cons ARDBAD (cons GHEGIR '()))) -> alternate definition for network

;; Example network definition:
;; Roads
(define ROADS
  (list
   (make-txsg (make-point -2.07 1607.25) (make-point 1703.62 1504))
   (make-txsg (make-point 1703.62 1504) (make-point 2003.04 1393.87))
   (make-txsg (make-point 1782.77 0) (make-point 1658.87 234.03))
   (make-txsg (make-point 1658.87 234.03) (make-point 2003.04 1393.87))
   (make-txsg (make-point 2003.04 1393.87) (make-point 1982.39 2144.15))
   (make-txsg (make-point 1982.39 2144.15) (make-point 2009.94 2305.9))
   (make-txsg (make-point 2009.94 2305.9) (make-point 2099.41 2539.94))
   (make-txsg (make-point 2099.41 2539.94) (make-point 2354.09 2856.57))
   (make-txsg (make-point 2354.09 2856.57) (make-point 2601.89 3110))
   (make-txsg (make-point 254.68 2219.86) (make-point 392.35 2168.24))
   (make-txsg (make-point 392.35 2168.24) (make-point 578.2 2212.98))
   (make-txsg (make-point 578.2 2212.98) (make-point 881.06 2247.4))
   (make-txsg (make-point 881.06 2247.4) (make-point 1087.56 2240.51))
   (make-txsg (make-point 1087.56 2240.51) (make-point 1982.39 2144.15))
   (make-txsg (make-point 1982.39 2144.15) (make-point 2832.48 1934.21))
   (make-txsg (make-point 2832.48 1934.21) (make-point 3008 1899.79))
   (make-txsg (make-point 2742.99 0) (make-point 2832.48 1934.21))
   (make-txsg (make-point 2832.48 1934.21) (make-point 2987.35 2267.43))
   (make-txsg (make-point 1094.44 0) (make-point 1792.34 2164.61))
   (make-txsg (make-point 1900.37 2152.98) (make-point 2009.94 2588.12))
   (make-txsg (make-point 2009.94 2588.12) (make-point 1841.28 2718.9))
   (make-txsg (make-point 1841.28 2718.9) (make-point 1731.15 2987.35))
   (make-txsg (make-point 1731.15 2987.35) (make-point 1686.41 3112.81))
   (make-txsg (make-point 0 850.78) (make-point 458.85 898.58))
   (make-txsg (make-point 458.85 898.58) (make-point 889.02 1182.17))
   (make-txsg (make-point 889.02 1182.17) (make-point 1077.02 1669.69))
   (make-txsg (make-point 1077.02 1669.69) (make-point 1268.2 2291.05))
   (make-txsg (make-point 1268.2 2291.05) (make-point 1242.71 2418.51))
   (make-txsg (make-point 1242.71 2418.51) (make-point 1153.49 2517.29))
   (make-txsg (make-point 1153.49 2517.29) (make-point 1045.15 2593.76))
   (make-txsg (make-point 1045.15 2593.76) (make-point 1118.44 3110))
   ))

;; Rail
(define RAIL
  (list
   (make-txsg (make-point 1414.52 -6.14) (make-point 1853.33 1448.93))
   (make-txsg (make-point 1853.33 1448.93) (make-point 1941.09 2148.1))
   (make-txsg (make-point 1941.09 2148.1) (make-point 2082.06 2674.2))
   (make-txsg (make-point 2082.06 2674.2) (make-point 2443.57 3110))
   ))


;; this is not the right thing, you need to replace this, an actual network list declaration is not needed.
;; Template for Network

;;cond vs match
#;(define (F network)
    (cond
      [(null? network) ...]
      [(txsg? network) ... (first xs) ... (F (rest xs))...]))

#; (define (F xs)
     (match xs
       [('()...)]
       [(cons x more) ... x ...(F more)..]))



;; intersecions : Network Netowrk -> ListOf<Point>
;; Compute the points of intersection between the ROAD and the RAIL network
(define (intersections ROAD RAIL)
  (match ROAD
    ['() '()]
    [(cons seg more) (append (intersect-one-segment seg ROAD)
                          (intersections more ROAD))]))

;; intersect-one-segment: tsxg Network -> ListOf<Point>
;; Compute points of intersection between a Transport Segment of the ROAD network and the RAIL network
(define (intersect-one-segment seg1 RAIL)
  (match RAIL
    ['() '()]
    [(cons seg2 more) (append ( intersect-two-segments seg1 seg2)
                      ( intersect-one-segment seg1 more))]))

;; intersect-one-segment: txsg txsg -> List<Point>
;; Compute points of intersection between two Transport Segments, seg1 from the ROAD network and seg2 from RAIL network
(define (intersect-two-segments seg1 seg2)
  (compute-intersection (txsg-startpoint seg1)
                        (txsg-endpoint seg1)
                        (txsg-startpoint seg2)
                        (txsg-endpoint seg2)))

;; compute-intersections : Point Point Point Point -> ListOf<Point>
;; Computes the point of intersection defined by the two line segments
;; p--p2 and q--q2, if there is one. Answers a list of zero or one element.
(define (compute-intersection p p2 q q2)
  (local [(define rx (- (point-lat p2) (point-lat p)))
          (define ry (- (point-lon p2) (point-lon p)))
          (define sx (- (point-lat q2) (point-lat q)))
          (define sy (- (point-lon q2) (point-lon q)))
          (define rxs (- (* rx sy) (* ry sx)))]
    (if (zero? rxs)
        '()
        (local [(define q-px (- (point-lat q) (point-lat p)))
                (define q-py (- (point-lon q) (point-lon p)))
                (define t (/ (- (* q-px sy) (* q-py sx)) rxs))
                (define u (/ (- (* q-px ry) (* q-py rx)) rxs))]
          (if (and (<= 0 t 1) (<= 0 u 1))
              (list (make-point (+ (point-lat p) (* t rx))
                                (+ (point-lon p) (* t ry))))
              '())))))

;; TODO: Write test cases for intersection computation


;; TODO: add rendering functions for road and rail networks

;;(scale 1/10 (rebder-points ( intersections roads rail)
;;                             (overlay/align "left" top")
;;                             (render-network roads "red"
;;                             (render-network rail "green"))))
