TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
    main.cpp \
    HashTable.cpp \
    ArabiziRules.cpp \
    Dictionary.cpp \
    Suggester.cpp \
    SpellChecker.cpp \
    Menu.cpp

HEADERS += \
    HashTable.h \
    ArabiziRules.h \
    Dictionary.h \
    Suggester.h \
    SpellChecker.h \
    Menu.h
