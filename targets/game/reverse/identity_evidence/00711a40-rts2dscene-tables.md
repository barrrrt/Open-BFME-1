# RTS2DScene's two tables and the bodies they name

The constructor 0x00712590 installs 0x01120A80 (SimpleSceneClass part) and
0x01120A50 (SubsystemInterface part). Slots are read from retail through the thunk
table; "exact" is `ilt_oracle.py check NAME RVA` answering CONFIRMED (exact).

| table, slot | body | name | was | oracle |
|---|---|---|---|---|
| 0x01120A50, 1 | 0x00711A40 | RTS2DScene::init | Rva00711A40 | exact |
| 0x01120A50, 4 | 0x00711A60 | RTS2DScene::reset | b_00711a60 | exact |
| 0x01120A50, 5 | 0x00711A50 | RTS2DScene::update | Rva00711A50 | exact |
| 0x01120A50, 7 | 0x00711AB0 | RTS2DScene::draw | unchanged | exact |
| 0x01120A80, 7 | 0x006FCB10 | SceneClass::Get_Ambient_Light | Rva006FCB10Body::body | exact |
| 0x01120A80, 9 | 0x006FCB30 | SceneClass::Get_Fog_Enable | Gen_006fcb30::m | exact |
| 0x01120A80, 24 | 0x006FCBB0 | SceneClass::Pre_Render_Processing | Rva006FCBB0Body::body | exact |
| 0x01120A80, 17 | 0x006FCBC0 | SimpleSceneClass::rva006FCBC0 | dup_006fcbc0 | no name known |
| 0x01120A80, 18 | 0x009448C0 | SimpleSceneClass::forwardBounds | Rva009448C0SceneView::forwardBounds | outside the thunk table |
| 0x01120A80, 19 | 0x009448D0 | SimpleSceneClass::rva009448D0 | Rva009448C0SceneView::rva009448D0 | outside the thunk table |

Slots 17 to 19 have no Zero Hour counterpart. SceneClass's table (0x0113CEC8) holds
_purecall there and SimpleSceneClass's (0x0113CF48) holds these three bodies, so the
class is proven and the member names are ours. 0x006FCBC0 returns +0x104, the last
word of SimpleSceneClass, which its constructor sets to 1.

## Two scene names that sat on the wrong copy

Retail holds several byte-identical copies of two bodies, and the ledger had given
the scene names to copies the tables do not use.

| name | table slot | now | before | oracle on the old address |
|---|---|---|---|---|
| SceneClass::Set_Fog_Enable | 0x01120A80, 8 | 0x006FCB20 (exact) | 0x003D4E20 | CONTRADICTED |
| SimpleSceneClass::Destroy_Iterator | 0x01120A80, 5 | 0x00942DB0 | 0x007C1100 | CONTRADICTED |

0x00942DB0 has no thunk, so the oracle cannot test it; seven tables hold it, among
them SimpleSceneClass's own in slot 5, between Create_Iterator and Set_Ambient_Light
as in Zero Hour. Nothing calls the thunks of 0x003D4E20 and 0x007C1100, so those two
get address-derived names in Rva006E7B50TinyBodies.cpp.

## Slot 7 of SubsystemInterface is draw

RTS2DScene::draw (0x00711AB0) and RTS3DScene::draw (0x00711920), both exact, sit in
slot 7 of their SubsystemInterface tables. The empty base body 0x009A16C0 is
therefore Zero Hour's `virtual void draw()`, moved from slot 6 to slot 7. The ledger
and about a dozen units still spell it `unidentifiedSlot07`.
