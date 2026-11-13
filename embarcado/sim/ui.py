"""Interface do simulador: menu de cenários (tela inicial) e editor/visualizador de um cenário."""
import datetime
import math

import pygame
import pygame_gui
from pygame_gui.elements import UIButton, UICheckBox, UIDropDownMenu, UILabel, UIPanel, UITextEntryLine
from pygame_gui.windows import UIConfirmationDialog

from sim import (V_MAX, ARENA_HALF, BEHAVIORS, BORDA_POS, DIST_POS, DIST_RANGE, EXPECTS, LINE_W, NO_TARGET, ROBOT_HALF,
                 STATE_NAMES, Sim, delete_scenario, duplicate_scenario, load_all, new_scenario, run_scenario,
                 save_scenario)

W, PANEL_W, HUD_H = 820, 360, 110          # tablado, painel do editor, rodapé
SIZE = (W + PANEL_W, W + HUD_H)
SPEEDS = ["0.25x", "0.5x", "1x", "2x", "4x", "8x", "16x"]
TEXT = (240, 240, 240)
BG = (60, 60, 70)


def fmt_date(iso):
    try:
        return datetime.datetime.fromisoformat(iso).strftime("%d/%m/%Y %H:%M")
    except (TypeError, ValueError):
        return "-"


def confirm(ui, text, action, title):
    return UIConfirmationDialog(pygame.Rect(SIZE[0] // 2 - 200, SIZE[1] // 2 - 100, 400, 200), text, ui,
                                window_title=title, action_short_name=action)


class App:
    def __init__(self, lib):
        pygame.init()
        self.lib = lib
        self.screen = pygame.display.set_mode(SIZE)
        pygame.display.set_caption("Simulador sumô")
        self.ui = pygame_gui.UIManager(SIZE)
        self.font = pygame.font.SysFont("monospace", 15)
        self.big = pygame.font.SysFont("sans", 24, bold=True)
        self.clock = pygame.time.Clock()
        self.results = {}  # caminho do JSON -> (passou, resultado, t_ms) do último "Rodar todos"

    def run(self):
        nxt, arg = "menu", None
        while nxt != "quit":
            self.ui.clear_and_reset()
            nxt, arg = self.menu(arg) if nxt == "menu" else self.editor(arg)
        return 0

    # ------------------------------------------------------------ menu
    def menu(self, select_path=None):
        ui, screen, font = self.ui, self.screen, self.font
        scs, errors = load_all()
        msg = f"{len(errors)} arquivo(s) com erro ignorado(s): " + "; ".join(errors) if errors else ""
        sel = next((i for i, s in enumerate(scs) if s["_path"] == select_path), 0 if scs else None)
        scroll, last_click, queue, total, dialog = 0, (None, 0), [], 0, None

        TX, TY, TW, ROW = 20, 60, SIZE[0] - 280, 30
        n_rows = (SIZE[1] - TY - ROW - 50) // ROW
        COLS = [("Nome", 10), ("Editado em", 350), ("Criado em", 515), ("Resultado", 680)]
        BX = TX + TW + 30
        names = ["Abrir", "Novo", "Duplicar", "Excluir", "Rodar todos", "Sair"]
        btn = {n: UIButton(pygame.Rect(BX, TY + i * 46 + (20 if i >= 4 else 0), 210, 38), n, manager=ui)
               for i, n in enumerate(names)}

        def update_buttons():
            for n in ("Abrir", "Duplicar", "Excluir"):
                btn[n].enable() if sel is not None and not queue else btn[n].disable()
            btn["Rodar todos"].disable() if queue or not scs else btn["Rodar todos"].enable()

        def reload(path=None):
            nonlocal scs, sel
            scs, _ = load_all()
            sel = next((i for i, s in enumerate(scs) if s["_path"] == path), 0 if scs else None)

        def ensure_visible():
            nonlocal scroll
            if sel is not None:
                scroll = min(max(scroll, sel - n_rows + 1), sel)

        while True:
            dt = self.clock.tick(60) / 1000
            for ev in pygame.event.get():
                if ev.type == pygame.QUIT:
                    return "quit", None
                consumed = ui.process_events(ev)
                if ev.type == pygame_gui.UI_BUTTON_PRESSED:
                    b = ev.ui_element
                    if b is btn["Sair"]:
                        return "quit", None
                    if b is btn["Novo"]:
                        return "editor", new_scenario()
                    if b is btn["Abrir"] and sel is not None:
                        return "editor", scs[sel]
                    if b is btn["Duplicar"] and sel is not None:
                        try:
                            c = duplicate_scenario(scs[sel])
                            reload(c["_path"])
                            msg = f"duplicado como '{c['name']}'"
                        except (OSError, ValueError) as e:
                            msg = f"erro ao duplicar: {e}"
                    if b is btn["Excluir"] and sel is not None:
                        dialog = confirm(ui, f"Excluir o cenário '{scs[sel]['name']}'? O arquivo JSON será apagado.",
                                         "Excluir", "Excluir cenário")
                    if b is btn["Rodar todos"]:
                        queue, total = list(scs), len(scs)
                        self.results.clear()
                elif ev.type == pygame_gui.UI_CONFIRMATION_DIALOG_CONFIRMED and ev.ui_element is dialog:
                    name = scs[sel]["name"]
                    try:
                        delete_scenario(scs[sel])
                        self.results.pop(str(scs[sel]["_path"]), None)
                        msg = f"'{name}' excluído"
                    except OSError as e:
                        msg = f"erro ao excluir: {e}"
                    neighbor = sel + 1 if sel + 1 < len(scs) else sel - 1
                    reload(scs[neighbor]["_path"] if neighbor >= 0 else None)
                    dialog = None
                if consumed or dialog and dialog.alive():
                    continue
                if ev.type == pygame.MOUSEBUTTONDOWN and ev.button == 1:
                    x, y = ev.pos
                    i = (y - TY - ROW) // ROW + scroll
                    if TX <= x < TX + TW and y >= TY + ROW and 0 <= i < len(scs) and i - scroll < n_rows:
                        now = pygame.time.get_ticks()
                        if last_click[0] == i and now - last_click[1] < 400 and not queue:
                            return "editor", scs[i]  # duplo clique abre
                        sel, last_click = i, (i, now)
                elif ev.type == pygame.MOUSEWHEEL:
                    scroll = max(0, min(scroll - ev.y, max(0, len(scs) - n_rows)))
                elif ev.type == pygame.KEYDOWN and scs and not queue:
                    if ev.key == pygame.K_DOWN: sel = min((sel or 0) + 1, len(scs) - 1); ensure_visible()
                    elif ev.key == pygame.K_UP: sel = max((sel or 0) - 1, 0); ensure_visible()
                    elif ev.key in (pygame.K_RETURN, pygame.K_KP_ENTER) and sel is not None:
                        return "editor", scs[sel]
                    elif ev.key == pygame.K_DELETE and sel is not None:
                        dialog = confirm(ui, f"Excluir o cenário '{scs[sel]['name']}'? O arquivo JSON será apagado.",
                                         "Excluir", "Excluir cenário")

            if queue:  # "Rodar todos": um cenário por quadro para a janela continuar respondendo
                sc = queue.pop(0)
                sim = run_scenario(self.lib, sc)
                self.results[str(sc["_path"])] = (sim.passed(), sim.result, sim.t)
                ok = sum(r[0] for r in self.results.values())
                msg = f"rodando {total - len(queue)}/{total}..." if queue else f"{ok}/{total} cenários ok"
            update_buttons()
            ui.update(dt)

            screen.fill(BG)
            screen.blit(self.big.render("Cenários", True, TEXT), (TX, 18))
            pygame.draw.rect(screen, (35, 35, 42), (TX, TY, TW, ROW * (n_rows + 1)))
            for title, cx in COLS:
                screen.blit(font.render(title, True, (170, 170, 190)), (TX + cx, TY + 7))
            if not scs:
                screen.blit(font.render("Nenhum cenário. Clique em Novo.", True, TEXT), (TX + 10, TY + ROW + 7))
            for r, sc in enumerate(scs[scroll:scroll + n_rows]):
                i, y = r + scroll, TY + ROW * (r + 1)
                if i == sel:
                    pygame.draw.rect(screen, (60, 90, 150), (TX, y, TW, ROW))
                elif r % 2:
                    pygame.draw.rect(screen, (42, 42, 50), (TX, y, TW, ROW))
                res = self.results.get(str(sc["_path"]))
                res_txt, color = ("", TEXT) if not res else (
                    (f"PASSOU {res[1]} {res[2] / 1000:.1f}s", (90, 220, 120)) if res[0]
                    else (f"FALHOU {res[1]} {res[2] / 1000:.1f}s", (240, 90, 90)))
                cells = [(sc["name"], TEXT), (fmt_date(sc["edited"]), TEXT), (fmt_date(sc["created"]), TEXT),
                         (res_txt, color)]
                for (txt, c), (_, cx), nxt_cx in zip(cells, COLS, [*(c[1] for c in COLS[1:]), TW]):
                    screen.blit(font.render(txt, True, c), (TX + cx, y + 7), area=pygame.Rect(0, 0, nxt_cx - cx - 4, ROW))
            if len(scs) > n_rows:
                screen.blit(font.render(f"{scroll + 1}-{min(scroll + n_rows, len(scs))} de {len(scs)} (role a lista)",
                                        True, (170, 170, 190)), (TX, TY + ROW * (n_rows + 1) + 5))
            screen.blit(font.render(msg or "duplo clique ou Enter abre · Delete exclui", True, TEXT),
                        (TX, SIZE[1] - 30), area=pygame.Rect(0, 0, SIZE[0] - 40, 20))
            ui.draw_ui(screen)
            pygame.display.flip()

    # ------------------------------------------------------------ editor
    def editor(self, original):
        ui, screen, font, lib = self.ui, self.screen, self.font, self.lib
        work = dict(original)  # edições ficam aqui até Salvar
        S = (W - 40) / (2 * ARENA_HALF)
        st = {"speed": 1.0, "paused": True, "sel": "robot", "drag": None, "msg": "",
              "dirty": work.get("_path") is None, "dialog": None, "after_confirm": None}
        sim = Sim(lib, work)
        w, fields = {}, {}  # widgets do painel; entry -> (quem, atributo)

        def px(x, y):
            return int(W / 2 + x * S), int(W / 2 - y * S)

        def mm(p):
            return (p[0] - W / 2) / S, (W / 2 - p[1]) / S

        def hit(b, x, y):
            dx, dy = x - b.x, y - b.y
            c, s = math.cos(-b.th), math.sin(-b.th)
            return abs(dx * c - dy * s) <= ROBOT_HALF and abs(dx * s + dy * c) <= ROBOT_HALF

        def body_of(key):
            return sim.robot if key == "robot" else sim.opp

        def set_paused(v):
            st["paused"] = v
            w["play"].set_text("Rodar" if v else "Pausar")

        def restart(pause=True):
            nonlocal sim
            sim = Sim(lib, work)
            if pause:
                set_paused(True)

        def edited():
            st["dirty"] = True
            restart()

        def refresh_fields():
            for entry, (who, attr) in fields.items():
                if not entry.is_focused:
                    entry.set_text(get_field(work, who, attr))

        def build_panel():
            if "panel" in w:
                w["panel"].kill()
            w.clear(); fields.clear()
            panel = UIPanel(pygame.Rect(W, 0, PANEL_W, SIZE[1]), manager=ui)
            w["panel"] = panel
            LW, EW, X0 = 125, PANEL_W - 150, 10
            y = 10

            def label(text, yy, width=LW, header=False):
                UILabel(pygame.Rect(X0, yy, width, 30), text.upper() if header else text, manager=ui, container=panel)

            def button(key, text, x, yy, width):
                w[key] = UIButton(pygame.Rect(X0 + x, yy, width, 30), text, manager=ui, container=panel)

            def row(text, who, attr, numeric=True):
                nonlocal y
                label(text, y)
                e = UITextEntryLine(pygame.Rect(X0 + LW, y, EW, 30), manager=ui, container=panel)
                if numeric:
                    e.set_allowed_characters(list("0123456789-."))
                e.set_text(get_field(work, who, attr))
                if who == "opp" and not work.get("opp"):
                    e.disable()
                fields[e] = (who, attr)
                y += 34

            def dropdown(key, text, options, selected, enabled=True):
                nonlocal y
                label(text, y)
                w[key] = UIDropDownMenu(options, selected, pygame.Rect(X0 + LW, y, EW, 30), manager=ui,
                                        container=panel)
                if not enabled:
                    w[key].disable()
                y += 34

            button("menu", "< Menu", 0, y, 110)
            button("save", "Salvar", 115, y, 110)
            y += 34
            button("play", "Rodar" if st["paused"] else "Pausar", 0, y, 110)
            button("restart", "Reiniciar", 115, y, 110)
            y += 34
            dropdown("speed", "Velocidade", SPEEDS, f"{st['speed']:g}x")
            y += 8

            label("Cenário", y, PANEL_W - 20, True); y += 30
            row("Nome", "sc", "name", numeric=False)
            dropdown("expect", "Esperado", EXPECTS, work["expect"])
            row("Duração (ms)", "sc", "duration")
            label("Criado em", y)
            UILabel(pygame.Rect(X0 + LW, y, EW, 30), fmt_date(work.get("created")), manager=ui, container=panel)
            y += 26
            label("Editado em", y)
            UILabel(pygame.Rect(X0 + LW, y, EW, 30), fmt_date(work.get("edited")), manager=ui, container=panel)
            y += 34

            label("Robô (azul)", y, PANEL_W - 20, True); y += 30
            row("X (mm)", "robot", "x"); row("Y (mm)", "robot", "y")
            row("Ângulo (°)", "robot", "ang"); row("Força", "robot", "forca")
            row("Vel. (mm/s)", "robot", "vel")
            y += 8

            label("Oponente (vermelho)", y, 200, True)
            w["opp_on"] = UICheckBox(pygame.Rect(X0 + 220, y + 7, 16, 16), "Ativo", manager=ui, container=panel,
                                     initial_state=bool(work.get("opp")))
            y += 30
            row("X (mm)", "opp", "x"); row("Y (mm)", "opp", "y")
            row("Ângulo (°)", "opp", "ang"); row("Força", "opp", "forca")
            row("Vel. (mm/s)", "opp", "vel")
            dropdown("behavior", "Comportamento", BEHAVIORS, work.get("opp_behavior", "parado"), bool(work.get("opp")))

        def save():
            try:
                save_scenario(work)
                self.results.pop(str(original.get("_path")), None)
                st["dirty"], st["msg"] = False, f"salvo em {work['_path']}"
                build_panel()
            except (OSError, ValueError) as e:
                st["msg"] = f"erro ao salvar: {e}"

        def leave(action):
            """Volta ao menu / fecha; pede confirmação se houver alterações não salvas."""
            result = ("menu", work.get("_path") or original.get("_path")) if action == "menu" else ("quit", None)
            if not st["dirty"]:
                return result
            st["after_confirm"] = result
            st["dialog"] = confirm(ui, "Há alterações não salvas. Descartar?", "Descartar", "Alterações não salvas")
            return None

        def typing():
            return any(e.is_focused for e in fields)

        build_panel()
        while True:
            dt = self.clock.tick(60) / 1000
            for ev in pygame.event.get():
                if ev.type == pygame.QUIT:
                    if (r := leave("quit")):
                        return r
                    continue
                consumed = ui.process_events(ev)

                if ev.type == pygame_gui.UI_CONFIRMATION_DIALOG_CONFIRMED and ev.ui_element is st["dialog"]:
                    return st["after_confirm"]
                elif ev.type == pygame_gui.UI_BUTTON_PRESSED:
                    b = ev.ui_element
                    if b is w.get("menu") and (r := leave("menu")):
                        return r
                    elif b is w.get("save"): save()
                    elif b is w.get("play"): set_paused(not st["paused"])
                    elif b is w.get("restart"): restart(pause=False)
                elif ev.type == pygame_gui.UI_DROP_DOWN_MENU_CHANGED:
                    el = ev.ui_element
                    if el is w.get("speed"):
                        st["speed"] = float(ev.text.rstrip("x"))
                    elif el is w.get("expect"):
                        work["expect"] = ev.text
                        edited()
                    elif el is w.get("behavior"):
                        work["opp_behavior"] = ev.text
                        edited()
                elif ev.type in (pygame_gui.UI_CHECK_BOX_CHECKED, pygame_gui.UI_CHECK_BOX_UNCHECKED) \
                        and ev.ui_element is w.get("opp_on"):
                    if ev.type == pygame_gui.UI_CHECK_BOX_CHECKED:
                        work.setdefault("opp", (300.0, 0.0, math.pi))
                    else:
                        work.pop("opp", None)
                        st["sel"] = "robot"
                    edited()
                    build_panel()
                elif ev.type == pygame_gui.UI_TEXT_ENTRY_CHANGED and ev.ui_element in fields:
                    try:
                        set_field(work, *fields[ev.ui_element], ev.text)
                        edited()
                    except (ValueError, KeyError, TypeError):
                        pass  # valor incompleto/inválido: mantém o anterior

                if consumed or (st["dialog"] and st["dialog"].alive()):
                    continue
                if ev.type == pygame.KEYDOWN:
                    if ev.key == pygame.K_s and ev.mod & pygame.KMOD_CTRL:
                        save()
                    elif typing():
                        pass
                    elif ev.key == pygame.K_ESCAPE and (r := leave("menu")): return r
                    elif ev.key == pygame.K_SPACE: set_paused(not st["paused"])
                    elif ev.unicode == "r": restart(pause=False)
                elif ev.type == pygame.MOUSEBUTTONDOWN and ev.button in (1, 3) and ev.pos[0] < W:
                    x, y = mm(ev.pos)
                    st["drag"] = next((k for k in ("robot", "opp") if body_of(k) and hit(body_of(k), x, y)), None)
                    if st["drag"]:
                        st["sel"] = st["drag"]
                elif ev.type == pygame.MOUSEBUTTONUP:
                    st["drag"] = None
                elif ev.type == pygame.MOUSEMOTION and st["drag"]:
                    key = st["drag"]
                    x, y = mm(ev.pos)
                    work[key] = (x, y, work[key][2])
                    edited()
                    refresh_fields()
                elif ev.type == pygame.MOUSEWHEEL and pygame.mouse.get_pos()[0] < W and body_of(st["sel"]):
                    step = 45 if pygame.key.get_mods() & pygame.KMOD_SHIFT else 5
                    x, y, th = work[st["sel"]]
                    work[st["sel"]] = (x, y, th + math.radians(step * ev.y))
                    edited()
                    refresh_fields()

            if not st["paused"] and not sim.result:
                sim.acc = getattr(sim, "acc", 0.0) + dt * 1000 * st["speed"]
                while sim.acc >= 1 and not sim.result:
                    sim.tick()
                    sim.acc -= 1
            ui.update(dt)

            screen.fill(BG)
            screen.set_clip(pygame.Rect(0, 0, W, W))  # desenho do tablado não invade painel/rodapé
            for half, color in ((ARENA_HALF, (235, 235, 235)), (ARENA_HALF - LINE_W, (15, 15, 15))):
                tl = px(-half, half)
                pygame.draw.rect(screen, color, (*tl, int(2 * half * S), int(2 * half * S)))

            def draw_body(key, color):
                b = body_of(key)
                pts = [px(*c) for c in b.corners()]
                pygame.draw.polygon(screen, color, pts)
                if key == st["sel"]:
                    pygame.draw.polygon(screen, (255, 255, 255), pts, 3)
                pygame.draw.line(screen, (255, 255, 0), px(b.x, b.y), px(*b.to_world(ROBOT_HALF, 0)), 3)

            if sim.opp:
                draw_body("opp", (200, 60, 60))
            draw_body("robot", (50, 110, 220))
            for (lx, ly, la), d in zip(DIST_POS, sim.brain.dist):
                o = sim.robot.to_world(lx, ly)
                L = DIST_RANGE if d == NO_TARGET else d
                a = sim.robot.th + la
                end = (o[0] + L * math.cos(a), o[1] + L * math.sin(a))
                pygame.draw.line(screen, (0, 220, 120) if d != NO_TARGET else (90, 90, 110), px(*o), px(*end), 1)
            for p, on in zip(BORDA_POS, sim.brain.boundary):
                pygame.draw.circle(screen, (255, 40, 40) if on else (40, 255, 40), px(*sim.robot.to_world(*p)), 5)
            screen.set_clip(None)

            dist_txt = " ".join("--" if d == NO_TARGET else str(d) for d in sim.brain.dist)
            lines = [
                f"{work['name']}{' *' if st['dirty'] else ''}  t={sim.t / 1000:5.2f}s  x{st['speed']:g}"
                f"{'  PAUSA' if st['paused'] else ''}",
                f"robô: {STATE_NAMES[sim.brain.state]:<11} motor=({sim.robot.cmd[0]:4d},{sim.robot.cmd[1]:4d})  "
                f"dist[F E D]={dist_txt}",
            ]
            if sim.opp_brain:
                lines.append(f"oponente: {STATE_NAMES[sim.opp_brain.state]:<11} "
                             f"motor=({sim.opp.cmd[0]:4d},{sim.opp.cmd[1]:4d})")
            if sim.result:
                lines[0] += f"  -> {sim.result.upper()} ({'ok' if sim.passed() else 'esperado ' + work['expect']})"
            lines.append(st["msg"] or "tablado: arrastar move · roda do mouse gira (shift 45°) · Ctrl+S salva")
            for i, s in enumerate(lines):
                screen.blit(font.render(s, True, TEXT), (10, W - 5 + i * 20), area=pygame.Rect(0, 0, W - 20, 20))
            ui.draw_ui(screen)
            pygame.display.flip()


# ------------------------------------------------------------ campos do editor
def get_field(sc, who, attr):
    if attr in ("x", "y", "ang"):
        p = sc.get(who)
        if not p:
            return ""
        return f"{(p[0], p[1], math.degrees(p[2]) % 360)[('x', 'y', 'ang').index(attr)]:.0f}"
    if attr == "forca":
        return f"{sc.get(who + '_strength', 1.0):g}"
    if attr == "vel":
        return f"{sc.get(who + '_vmax', V_MAX):g}"
    if attr == "name":
        return sc["name"]
    return str(sc.get("duration_ms", 20000))  # duration


def set_field(sc, who, attr, text):
    """Aplica o texto digitado no cenário. ValueError = valor inválido (ignorado até ficar válido)."""
    if attr in ("x", "y", "ang"):
        x, y, th = sc[who]
        v = float(text)
        if attr == "x": x = v
        elif attr == "y": y = v
        else: th = math.radians(v)
        sc[who] = (x, y, th)
    elif attr == "forca":
        v = float(text)
        if v <= 0:
            raise ValueError("força deve ser > 0")
        sc[who + "_strength"] = v
    elif attr == "vel":
        v = float(text)
        if v <= 0:
            raise ValueError("velocidade deve ser > 0")
        sc[who + "_vmax"] = v
    elif attr == "name":
        if not text.strip():
            raise ValueError("nome vazio")
        sc["name"] = text.strip()
    else:
        v = int(text)
        if v <= 0:
            raise ValueError("duração deve ser > 0")
        sc["duration_ms"] = v


def run_app(lib):
    return App(lib).run()
