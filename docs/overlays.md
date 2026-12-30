# What each part of the game does

Addresses are EUR. The game's code is one main part, always in memory, and 23 overlays that are loaded when a screen needs them.
**Certain** = the game's own scene name agrees with the files or texts the overlay uses. **Likely** = one kind of evidence only.

## How a scene starts

Main holds a table of 31 scenes at `0x02067f38`. Each row has 16 bytes: {function, slot, second slot, Japanese name}.
**Slots are not overlay numbers.** Slot `0xe` is overlay 0, for example, and slot 2 is overlay 3.

Overlays share memory, so only one per address can be loaded:

| Load address | Overlays |
|---|---|
| `021b6420` | 0, 3, 7, 8, 9, 20 |
| `021bb3e0`, above 3 | 4, 5, 6, 10, each loaded together with 3 |
| `0225e2c0`, above 0 | 1, 2, 11 to 19, 21, 22, each loaded together with 0 |

Four scenes run from main itself: "Story" (ストーリー), "3D script", "Duel (B selection)" and "Duel only".

## Overlays

| Ov | What it is | Scene, with its Japanese name | Entry | Other evidence | Sure |
|---|---|---|---|---|---|
| 0 | Story base: scripts, portraits, backgrounds, name entry | Name entry 名前入力 | `021c41ac` | `bustup/`, `bg2d/`, `/name/` | certain |
| 1 | Recipe viewer | レシピビュアー | `0225e2c0` | `RecipeViewer/` | certain |
| 2 | "Satellite" screen | サテライト | `0225e2c0` | `satellite/` | certain |
| 3 | Shared card screens; gallery; portrait and background viewer | Gallery ギャラリー; Ｂアップ＆背景 | `021b66b4`, `021b923c` | `/card128/`, `/card24/`, "ATK/", "DEF/" | certain |
| 4 | Card passwords | パスワード | `021bb764` | names of what a password gives, such as "The Chosen One" | certain |
| 5 | Kiosk: buying card packs | キオスク | `021bb73c` | `/pack2d/`, `/pack3d/` | certain |
| 6 | Tutorial | チュートリアル | `021bb728` | no file names or texts of its own | likely |
| 7 | Credits | クレジット | `021b66fc` | staff names | certain |
| 8 | Game over | ゲームオーバー | `021b66a0` | no file names or texts of its own | likely |
| 9 | Notice | 注意書き | `021b6640` | no file names or texts of its own | likely |
| 10 | Card list | カードリスト | `021bb710` | `/card24/`, `/pack3d_d/` | certain |
| 11 | Trunk: decks, side deck, choice of cards to trade | トランク, サイド交換, トレード候補 | `0225e2f8`, `0225e2dc`, `0225e2c0` | `Trunk/deck_menu` | certain |
| 12 | Ending | エンディング | `0225e2c0` | `/ending/` | certain |
| 13 | Logo screens at start-up | ロゴ | `0225e2c0` | `/logo/nintendo`, `konamilogo256` | certain |
| 14 | Title screen | タイトル | `0225e2c0` | `title/` | certain |
| 15 | Map; information about a duelist; script test | マップ, デュエリスト情報, スクリプトテスト | `0225e2c8`, `02266420`, `0225e2c0` | `map/`, `map_2d/`, `Duelist/` | certain |
| 16 | Rooms | 部屋 | `0225e2c0` | `room/`, with `kiosk`, `pc`, `save`, `deck` and `exit` | certain |
| 17 | Mail | メール | `0225e2c0` | `/pc/`: it opens from the PC | certain |
| 18 | PC menu | ＰＣメニュー | `0225e2c0` | `/pc/jp0202` | certain |
| 19 | "D menu" | Ｄメニュー | `0225e2c0` | `dmenu/`, `dmenu/duel_disk` | certain |
| 20 | The duel | none of its own: the duel scenes run from main | | nearly 100 `/duel2d/` paths | certain |
| 21 | Rock-paper-scissors before a duel | none | | `/janken/` (janken = rock-paper-scissors), `/Janken/Coin_gu` | likely |
| 22 | Wireless play; receiving a card | 通信, カードゲット | `0225e2c0`, `02264c60` | `/WLink/`, `ts_trade_ok` | certain |

## Compared with GX Spirit Caller

*GX Spirit Caller* grew out of this game. Its duel is our overlay 20 taken further, and its main part keeps much of ours.
Most of the other screens were written anew. The parts line up like this: 20 is its overlay 2, 0 is its 0, 13 is its 1, 22 is its 4 and 7 is its 21.
Set `GX_ROOT` to the Spirit Caller checkout. Then `python tools/twins.py` lists the likely counterpart of each function.
