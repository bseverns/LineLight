# Schematic status — no validated netlist

`LineLight-1.kicad_sch` is a starter drawing with placed symbols and labels but zero wires. It is not suitable for ERC, PCB layout or assembly. Its U1 LM358 and J3/J4 ProMicro connector symbols conflict with the candidate BOM's U1 Pro Mini / U2 MCP6002 and with AVR A0/A1/A2/D9 firmware pins. The candidate buck and complete FTDI mapping are not established on the drawing.

Use [the stage-readiness dossier](../docs/STAGE_READINESS.md) as the risk register and proposed passive stereo-through architecture. The old mono summer-to-powered-buffer through diagram is withdrawn. Complete an exact pin/net schematic, BOM and power-off fault analysis before placing or ordering a board; review ERC warnings rather than treating a tool pass on an unwired drawing as evidence.
