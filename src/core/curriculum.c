#include "core/curriculum.h"

static const Phrase UNIT_GREETINGS[] = {
    { "Hola",          "Hello" },
    { "Adiós",         "Goodbye" },
    { "Buenos días",   "Good morning" },
    { "Buenas noches", "Good night" },
    { "Gracias",       "Thank you" },
    { "Por favor",     "Please" },
    { "Lo siento",     "I am sorry" },
    { "¿Cómo estás?",  "How are you?" },
    { "Mucho gusto",   "Nice to meet" }
};

static const Phrase UNIT_FOOD[] = {
    { "Agua",          "Water" },
    { "Pan",           "Bread" },
    { "Leche",         "Milk" },
    { "Café",          "Coffee" },
    { "Manzana",       "Apple" },
    { "Queso",         "Cheese" },
    { "Arroz",         "Rice" },
    { "Pollo",         "Chicken" },
    { "La cuenta",     "The check" }
};

static const Phrase UNIT_FAMILY[] = {
    { "Madre",         "Mother" },
    { "Padre",         "Father" },
    { "Hermano",       "Brother" },
    { "Hermana",       "Sister" },
    { "Hijo",          "Son" },
    { "Hija",          "Daughter" },
    { "Abuelo",        "Grandfather" },
    { "Abuela",        "Grandmother" },
    { "Niño",          "Boy" }
};

static const Phrase UNIT_TRAVEL[] = {
    { "Aeropuerto",    "Airport" },
    { "Tren",          "Train" },
    { "Autobús",       "Bus" },
    { "Hotel",         "Hotel" },
    { "Mapa",          "Map" },
    { "Calle",         "Street" },
    { "Derecha",       "Right" },
    { "Izquierda",     "Left" },
    { "¿Dónde está?",  "Where is it?" }
};

static const Phrase UNIT_NUMBERS_TIME[] = {
    { "Uno",           "One" },
    { "Dos",           "Two" },
    { "Tres",          "Three" },
    { "Diez",          "Ten" },
    { "Hoy",           "Today" },
    { "Mañana",        "Tomorrow" },
    { "Ayer",          "Yesterday" },
    { "Hora",          "Hour" },
    { "Semana",        "Week" }
};

static const Phrase UNIT_DAILY_ROUTINE[] = {
    { "Despertar",     "Wake up" },
    { "Dormir",        "Sleep" },
    { "Comer",         "Eat" },
    { "Beber",         "Drink" },
    { "Trabajar",      "Work" },
    { "Estudiar",      "Study" },
    { "Leer",          "Read" },
    { "Escribir",      "Write" },
    { "Caminar",       "Walk" }
};

static const Phrase UNIT_HOME_PLACES[] = {
    { "Casa",          "House" },
    { "Cocina",        "Kitchen" },
    { "Baño",          "Bathroom" },
    { "Cuarto",        "Bedroom" },
    { "Puerta",        "Door" },
    { "Ventana",       "Window" },
    { "Escuela",       "School" },
    { "Tienda",        "Store" },
    { "Parque",        "Park" }
};

static const Phrase UNIT_COMMON_VERBS[] = {
    { "Hablar",        "Speak" },
    { "Escuchar",      "Listen" },
    { "Mirar",         "Look" },
    { "Correr",        "Run" },
    { "Abrir",         "Open" },
    { "Cerrar",        "Close" },
    { "Ayudar",        "Help" },
    { "Comprar",       "Buy" },
    { "Viajar",        "Travel" }
};

static const Unit UNITS[NUM_UNITS] = {
    { "Greetings",     9u, UNIT_GREETINGS },
    { "Food & Drink",  9u, UNIT_FOOD },
    { "Family",        9u, UNIT_FAMILY },
    { "Travel",        9u, UNIT_TRAVEL },
    { "Numbers/Time",  9u, UNIT_NUMBERS_TIME },
    { "Daily Life",    9u, UNIT_DAILY_ROUTINE },
    { "Home & Place",  9u, UNIT_HOME_PLACES },
    { "Common Verbs",  9u, UNIT_COMMON_VERBS }
};

uint8_t curriculum_unit_count(void) {
    return NUM_UNITS;
}

const Unit *curriculum_get_unit(uint8_t unit_index) {
    if (unit_index >= NUM_UNITS) {
        return NULL;
    }
    return &UNITS[unit_index];
}

const Phrase *curriculum_get_phrase(uint8_t unit_index, uint8_t phrase_index) {
    const Unit *u = curriculum_get_unit(unit_index);
    if (!u || phrase_index >= u->phrase_count) {
        return NULL;
    }
    return &u->phrases[phrase_index];
}
