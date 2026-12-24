// The page's own texts in the game's seven languages (PD209): the settings, the skip button, the touch controls and the
// messages. The game's own texts come from kao.pak (text/localize.win/denis.<lang>). Languages are named as kao.ini
// does. A missing text falls back to English.
export const LANGS = {
  ENG: { tag: 'en', name: 'English' }, NEE: { tag: 'nl', name: 'Nederlands' }, DE: { tag: 'de', name: 'Deutsch' },
  FR: { tag: 'fr', name: 'Français' }, ES: { tag: 'es', name: 'Español' }, ITA: { tag: 'it', name: 'Italiano' },
  PL: { tag: 'pl', name: 'Polski' },
};
const ORDER = ['ENG', 'NEE', 'DE', 'FR', 'ES', 'ITA', 'PL'];
const T = {
  settings: ['Settings', 'Instellingen', 'Einstellungen', 'Réglages', 'Ajustes', 'Impostazioni', 'Ustawienia'],
  gearHint: ['Settings (F10) · F9 hides or shows all buttons', 'Instellingen (F10) · F9 verbergt of toont alle knoppen', 'Einstellungen (F10) · F9 blendet alle Tasten aus oder ein', 'Réglages (F10) · F9 masque ou affiche tous les boutons', 'Ajustes (F10) · F9 oculta o muestra todos los botones', 'Impostazioni (F10) · F9 nasconde o mostra tutti i pulsanti', 'Ustawienia (F10) · F9 ukrywa lub pokazuje wszystkie przyciski'],
  language: ['Language', 'Taal', 'Sprache', 'Langue', 'Idioma', 'Lingua', 'Język'],
  volume: ['Master volume', 'Hoofdvolume', 'Gesamtlautstärke', 'Volume général', 'Volumen general', 'Volume generale', 'Głośność ogólna'],
  resolution: ['3D resolution', '3D-resolutie', '3D-Auflösung', 'Résolution 3D', 'Resolución 3D', 'Risoluzione 3D', 'Rozdzielczość 3D'],
  autoScreen: ['Auto (screen)', 'Automatisch (scherm)', 'Automatisch (Bildschirm)', 'Auto (écran)', 'Automática (pantalla)', 'Automatica (schermo)', 'Automatyczna (ekran)'],
  original: ['original', 'origineel', 'Original', 'original', 'original', 'originale', 'oryginał'],
  renderScale: ['Render scale', 'Renderschaal', 'Renderskalierung', 'Échelle de rendu', 'Escala de renderizado', 'Scala di rendering', 'Skala renderowania'],
  smoothing: ['Edge smoothing', 'Randen verzachten', 'Kantenglättung', 'Lissage des bords', 'Suavizado de bordes', 'Smussatura dei bordi', 'Wygładzanie krawędzi'],
  off: ['Off', 'Uit', 'Aus', 'Non', 'No', 'No', 'Wyłączone'],
  touch: ['Touch controls', 'Aanraakknoppen', 'Touch-Steuerung', 'Commandes tactiles', 'Controles táctiles', 'Comandi touch', 'Sterowanie dotykowe'],
  auto: ['Auto', 'Automatisch', 'Automatisch', 'Auto', 'Automático', 'Automatico', 'Automatycznie'],
  always: ['Always on', 'Altijd aan', 'Immer an', 'Toujours', 'Siempre', 'Sempre', 'Zawsze'],
  controls: ['Movement controls', 'Besturing', 'Bewegungssteuerung', 'Déplacements', 'Control de movimiento', 'Controlli di movimento', 'Sterowanie ruchem'],
  camera: ['Camera-relative', 'Volgens de camera', 'Kamerabezogen', 'Selon la caméra', 'Según la cámara', 'Rispetto alla telecamera', 'Względem kamery'],
  tank: ['Tank controls (original PC)', 'Tankbesturing (originele pc-versie)', 'Panzersteuerung (PC-Original)', 'Façon char (PC d’origine)', 'Tipo tanque (PC original)', 'Tipo carro armato (PC originale)', 'Czołgowe (oryginał PC)'],
  shape: ['Picture shape', 'Beeldvorm', 'Bildformat', 'Format d’image', 'Formato de imagen', 'Formato immagine', 'Kształt obrazu'],
  fit: ['Fit the screen', 'Schermvullend', 'Bildschirmfüllend', 'Adapté à l’écran', 'Ajustar a la pantalla', 'Adatta allo schermo', 'Dopasuj do ekranu'],
  note: ['Movement controls take effect at the next start. Music, sound, brightness and keys are in the game’s own Options.', 'De besturing verandert bij de volgende start. Muziek, geluid, helderheid en toetsen staan in de opties van het spel zelf.', 'Die Bewegungssteuerung ändert sich beim nächsten Start. Musik, Ton, Helligkeit und Tasten stehen in den Optionen des Spiels.', 'Les déplacements changent au prochain démarrage. Musique, sons, luminosité et touches se règlent dans les options du jeu.', 'El control de movimiento cambia en el próximo inicio. Música, sonido, brillo y teclas están en las opciones del juego.', 'I controlli di movimento cambiano al prossimo avvio. Musica, suoni, luminosità e tasti sono nelle opzioni del gioco.', 'Sterowanie ruchem zmieni się przy następnym uruchomieniu. Muzyka, dźwięk, jasność i klawisze są w opcjach samej gry.'],
  skipButton: ['Show skip button', 'Overslaanknop tonen', 'Überspringen-Taste anzeigen', 'Afficher le bouton Passer', 'Mostrar el botón Saltar', 'Mostra il pulsante Salta', 'Pokaż przycisk pomijania'],
  fps: ['Show FPS counter', 'FPS-teller tonen', 'FPS-Anzeige einblenden', 'Afficher les images/s', 'Mostrar contador de FPS', 'Mostra contatore FPS', 'Pokaż licznik FPS'],
  vibration: ['Controller vibration', 'Controllertrilling', 'Controller-Vibration', 'Vibration de la manette', 'Vibración del mando', 'Vibrazione del controller', 'Wibracje kontrolera'],
  deadzone: ['Controller dead zone', 'Dode zone controller', 'Controller-Totzone', 'Zone morte du stick', 'Zona muerta del mando', 'Zona morta del controller', 'Martwa strefa gałki'],
  exportSave: ['Export saved game', 'Opgeslagen spel exporteren', 'Spielstand exportieren', 'Exporter une sauvegarde', 'Exportar partida', 'Esporta salvataggio', 'Eksportuj zapis gry'],
  save: ['Saved game', 'Opgeslagen spel', 'Spielstand', 'Sauvegarde', 'Partida', 'Salvataggio', 'Zapis gry'],
  exportButton: ['Export', 'Exporteren', 'Exportieren', 'Exporter', 'Exportar', 'Esporta', 'Eksportuj'],
  current: ['Current game', 'Huidig spel', 'Aktuelles Spiel', 'Partie en cours', 'Partida actual', 'Partita attuale', 'Bieżąca gra'],
  slot: ['Slot {n}', 'Plaats {n}', 'Platz {n}', 'Emplacement {n}', 'Ranura {n}', 'Slot {n}', 'Miejsce {n}'],
  noSave: ['No saved game yet.', 'Nog geen opgeslagen spel.', 'Noch kein Spielstand.', 'Aucune sauvegarde pour l’instant.', 'Todavía no hay partidas guardadas.', 'Ancora nessun salvataggio.', 'Brak zapisanej gry.'],
  exported: ['{name} exported.', '{name} geëxporteerd.', '{name} exportiert.', '{name} exporté.', '{name} exportado.', '{name} esportato.', 'Wyeksportowano {name}.'],
  fullscreen: ['Fullscreen', 'Volledig scherm', 'Vollbild', 'Plein écran', 'Pantalla completa', 'Schermo intero', 'Pełny ekran'],
  close: ['Close', 'Sluiten', 'Schließen', 'Fermer', 'Cerrar', 'Chiudi', 'Zamknij'],
  picture: ['3D picture: {w} × {h} pixels at {s}×', '3D-beeld: {w} × {h} pixels bij {s}×', '3D-Bild: {w} × {h} Pixel bei {s}×', 'Image 3D : {w} × {h} pixels à {s}×', 'Imagen 3D: {w} × {h} píxeles a {s}×', 'Immagine 3D: {w} × {h} pixel a {s}×', 'Obraz 3D: {w} × {h} pikseli przy {s}×'],
  gpuLimit: ['GPU limit', 'grens van de videokaart', 'Grenze der Grafikkarte', 'limite de la carte graphique', 'límite de la tarjeta gráfica', 'limite della scheda grafica', 'limit karty graficznej'],
  fallback: ['{f} did not fit in the graphics memory, so this is used instead', '{f} paste niet in het videogeheugen, daarom wordt dit gebruikt', '{f} passte nicht in den Grafikspeicher, deshalb wird dies verwendet', '{f} ne tenait pas dans la mémoire graphique ; ceci est utilisé à la place', '{f} no cabía en la memoria gráfica, así que se usa esto', '{f} non entrava nella memoria grafica, quindi si usa questo', '{f} nie zmieścił się w pamięci karty, więc użyto tego'],
  noMsaa: ['this graphics card has no MSAA', 'deze videokaart heeft geen MSAA', 'diese Grafikkarte hat kein MSAA', 'cette carte graphique n’a pas le MSAA', 'esta tarjeta gráfica no tiene MSAA', 'questa scheda grafica non ha MSAA', 'ta karta graficzna nie obsługuje MSAA'],
  otherMsaa: ['{a}× MSAA is not available here: {b}× is used', '{a}× MSAA is hier niet beschikbaar: {b}× wordt gebruikt', '{a}× MSAA ist hier nicht verfügbar: {b}× wird verwendet', 'MSAA {a}× indisponible ici : {b}× est utilisé', 'MSAA {a}× no está disponible aquí: se usa {b}×', 'MSAA {a}× non disponibile qui: si usa {b}×', 'MSAA {a}× jest tu niedostępne: użyto {b}×'],
  skip: ['Skip', 'Overslaan', 'Überspringen', 'Passer', 'Saltar', 'Salta', 'Pomiń'],
  tapToSkip: ['Tap to skip', 'Tik om over te slaan', 'Zum Überspringen tippen', 'Toucher pour passer', 'Toca para saltar', 'Tocca per saltare', 'Dotknij, aby pominąć'],
  tPause: ['Pause', 'Pauze', 'Pause', 'Pause', 'Pausa', 'Pausa', 'Pauza'],
  tStepL: ['◀ Step', '◀ Stap', '◀ Schritt', '◀ Pas', '◀ Paso', '◀ Passo', '◀ Krok'],
  tStepR: ['Step ▶', 'Stap ▶', 'Schritt ▶', 'Pas ▶', 'Paso ▶', 'Passo ▶', 'Krok ▶'],
  tLook: ['Look', 'Kijk', 'Blick', 'Voir', 'Mirar', 'Guarda', 'Patrz'],
  tCamera: ['Camera', 'Camera', 'Kamera', 'Caméra', 'Cámara', 'Camera', 'Kamera'],
  tFlag: ['Flag', 'Vlag', 'Flagge', 'Drapeau', 'Bandera', 'Bandiera', 'Flaga'],
  tTail: ['Tail', 'Staart', 'Schwanz', 'Queue', 'Cola', 'Coda', 'Ogon'],
  tGlove: ['Glove', 'Gooi', 'Werfen', 'Gant', 'Guante', 'Guanto', 'Rzut'],
  tPunch: ['Punch', 'Stoot', 'Schlag', 'Coup', 'Golpe', 'Pugno', 'Cios'],
  tJump: ['Jump', 'Spring', 'Sprung', 'Saut', 'Salto', 'Salto', 'Skok'],
  ended: ['KAO the Kangaroo has ended. You can close this window.', 'KAO the Kangaroo is afgesloten. Je kunt dit venster sluiten.', 'KAO the Kangaroo ist beendet. Du kannst dieses Fenster schließen.', 'KAO the Kangaroo est terminé. Tu peux fermer cette fenêtre.', 'KAO the Kangaroo ha terminado. Puedes cerrar esta ventana.', 'KAO the Kangaroo è terminato. Puoi chiudere questa finestra.', 'KAO the Kangaroo zakończył działanie. Możesz zamknąć to okno.'],
  again: ['Play again', 'Opnieuw spelen', 'Noch einmal spielen', 'Rejouer', 'Jugar de nuevo', 'Gioca di nuovo', 'Zagraj ponownie'],
  soundHint: ['Click or press a key to turn on the sound', 'Klik of druk op een toets om het geluid aan te zetten', 'Klicke oder drücke eine Taste, um den Ton einzuschalten', 'Clique ou appuie sur une touche pour activer le son', 'Haz clic o pulsa una tecla para activar el sonido', 'Fai clic o premi un tasto per attivare l’audio', 'Kliknij lub naciśnij klawisz, aby włączyć dźwięk'],
  isolation: ['This page needs cross-origin isolation (COOP and COEP headers).', 'Deze pagina heeft cross-origin isolation nodig (COOP- en COEP-headers).', 'Diese Seite braucht Cross-Origin-Isolation (COOP- und COEP-Header).', 'Cette page a besoin de l’isolation cross-origin (en-têtes COOP et COEP).', 'Esta página necesita aislamiento de origen cruzado (cabeceras COOP y COEP).', 'Questa pagina richiede l’isolamento cross-origin (intestazioni COOP e COEP).', 'Ta strona wymaga izolacji cross-origin (nagłówki COOP i COEP).'],
  contextLost: ['The graphics were reset by the browser; waiting for them to come back…', 'De browser heeft de graphics opnieuw gestart; even wachten…', 'Der Browser hat die Grafik zurückgesetzt; einen Moment…', 'Le navigateur a réinitialisé l’affichage ; un instant…', 'El navegador reinició los gráficos; un momento…', 'Il browser ha reimpostato la grafica; un momento…', 'Przeglądarka zresetowała grafikę; chwileczkę…'],
  loading: ['Loading…', 'Laden…', 'Laden…', 'Chargement…', 'Cargando…', 'Caricamento…', 'Ładowanie…'],
  waiting: ['The server is busy ({status}). Trying again in {s} s…', 'De server is druk ({status}). Nieuwe poging over {s} s…', 'Der Server ist ausgelastet ({status}). Neuer Versuch in {s} s…', 'Le serveur est occupé ({status}). Nouvel essai dans {s} s…', 'El servidor está ocupado ({status}). Nuevo intento en {s} s…', 'Il server è occupato ({status}). Nuovo tentativo tra {s} s…', 'Serwer jest zajęty ({status}). Kolejna próba za {s} s…'],
  noConnection: ['no connection', 'geen verbinding', 'keine Verbindung', 'pas de connexion', 'sin conexión', 'nessuna connessione', 'brak połączenia'],
  gaveUp: ['{file} could not be loaded ({status}). Your progress is kept.', '{file} kon niet worden geladen ({status}). Je voortgang blijft bewaard.', '{file} konnte nicht geladen werden ({status}). Dein Fortschritt bleibt erhalten.', 'Impossible de charger {file} ({status}). Ta progression est conservée.', 'No se pudo cargar {file} ({status}). Tu progreso se conserva.', 'Impossibile caricare {file} ({status}). I tuoi progressi sono conservati.', 'Nie udało się wczytać {file} ({status}). Twój postęp jest zachowany.'],
  retry: ['Try again', 'Opnieuw proberen', 'Erneut versuchen', 'Réessayer', 'Reintentar', 'Riprova', 'Spróbuj ponownie'],
  stopped: ['The game stopped: {s}', 'Het spel is gestopt: {s}', 'Das Spiel wurde angehalten: {s}', 'Le jeu s’est arrêté : {s}', 'El juego se detuvo: {s}', 'Il gioco si è fermato: {s}', 'Gra została zatrzymana: {s}'],
};

let at = 0;
const listeners = new Set();
/** The text of a key in the chosen language, {name} replaced from vars. */
export function t(key, vars) {
  const row = T[key];
  if (!row) throw new Error('no page text: ' + key);
  return (row[at] || row[0]).replace(/\{(\w+)\}/g, (m, k) => (vars && k in vars ? vars[k] : m));
}
/** Every [data-text] element below root gets its text; [data-label] its accessible name. */
export function fillTexts(root = document) {
  for (const e of root.querySelectorAll('[data-text]')) e.textContent = t(e.dataset.text);
  for (const e of root.querySelectorAll('[data-label]')) e.setAttribute('aria-label', t(e.dataset.label));
}
export function setTextLanguage(lang) {
  at = Math.max(0, ORDER.indexOf(lang));
  document.documentElement.lang = LANGS[ORDER[at]].tag;
  fillTexts();
  for (const f of listeners) f();
}
export const onTextLanguage = (f) => { listeners.add(f); };
export const textKeys = () => Object.entries(T);   // for the check that every text has seven translations

/** The language of the browser among the seven, else English. */
export function browserLanguage() {
  for (const l of navigator.languages || [navigator.language || '']) {
    const hit = ORDER.find((k) => LANGS[k].tag === String(l).slice(0, 2).toLowerCase());
    if (hit) return hit;
  }
  return 'ENG';
}
