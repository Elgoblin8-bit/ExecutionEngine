## High Level Overview
This should serve as a basic understanding of the large components of this project. A main application server (slipstream) and two clients that it coordinates with. 
```mermaid
---
config:
  layout: fixed
---
flowchart TB
 subgraph MarketData["Market Data Client"]
        MDQuotes["Quotes"]
  end
 subgraph Slipstream["Main Application (Slipstream) Server"]
        NetworkLayer["Network Layer"]
        BusinessLayer["Business Layer"]
  end
 subgraph OrderEntry["Order Entry Client"]
        OEQuotes["Trades"]
        OEOrders["New Orders/Exec Report"]
  end
    NetworkLayer -- Process --> BusinessLayer
    MDQuotes -- Send Quote --> NetworkLayer
    OEQuotes -- Send Trade --> NetworkLayer
    BusinessLayer -- Send data back
    --> OEOrders

     NetworkLayer:::processStyle
     BusinessLayer:::processStyle
    classDef marketDataStyle stroke:#2dd4bf,fill:#f0fdfa
    classDef slipstreamStyle stroke:#818cf8,fill:#eef2ff
    classDef orderEntryStyle stroke:#a78bfa,fill:#f5f3ff
    classDef processStyle stroke:#4ade80,fill:#f0fdf4
```

## Market Data Client Basic Overview

```mermaid
---
config:
  layout: fixed
---
flowchart TB
    A["CSV Data"] --> B["Process Data"]
    B -- Extract Quote Specific Data --> C["Turn into quotes"]
    C --> D["Market Data Client"]
    D -- "1. Connect via API" --> F["Order Gateway"]
    F -- Send quote bytestreams to slipstream --> E["Shared queue (lives on main app)"]
    E -- decoder in slipstream handles entries from queue --> G["Slipstream Server"]

     A:::csvData
     B:::processing
     C:::processing
     D:::client
     F:::gatewayconnection
     E:::sending
     G:::gateway
   
```
