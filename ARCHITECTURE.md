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
```
