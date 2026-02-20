//# Add v to A[a...b] 
update(B1, a, v) 
update(B1, b + 1, -v) 
update(B2, a, v * (a-1)) 
update(B2, b + 1, -v * b)  
//# Return sum A[1...b]
query(b): query(B1, b) * b - query(B2, b)
//# Return sum A[a...b]
query(a, b): query(b) - query(a-1)
