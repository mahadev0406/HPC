8x8 Mesh vs Torus Topology Comparison

This repository compares the performance of two 8x8 Network-on-Chip (NoC) topologies:

8x8 Mesh
8x8 Torus

The comparison focuses on latency versus injection rate and how each topology behaves as network traffic increases.

Performance Metrics

Injection Rate is the rate at which packets are injected into the network. Higher injection rates increase network traffic and can lead to congestion.

Latency is the average time taken by a packet to travel from its source to its destination.

The saturation point is where latency starts increasing significantly due to network congestion.

8x8 Mesh

The 8x8 Mesh consists of 64 nodes arranged in an 8x8 grid, with each node connected to its neighboring nodes.

In the results, latency increases significantly with injection rate, reaching 469.906 at an injection rate of 0.30. The Mesh shows increasing latency throughout the tested range.

8x8 Torus

The 8x8 Torus extends the Mesh by adding wrap-around connections between opposite edges. These additional paths help reduce congestion and improve traffic handling.

Latency remains relatively stable, around 31 to 42, up to an injection rate of 0.24. At 0.30, latency sharply increases to 505.365, indicating that the Torus reaches its saturation region around this injection rate.

Comparison

The Torus maintains lower and more stable latency over most of the tested range, while the Mesh experiences a stronger increase in latency as traffic increases.

Conclusion

The results show that the Torus handles increasing traffic more effectively than the Mesh. Its additional connections allow it to maintain low latency for higher injection rates before reaching saturation.
