/*
 * file: location-proj2.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 2
 * due date: 07-17-2020
 * version 1
 *
 * this file contains the implementation of the Location header file. The job
 * this cpp file is to only generate neighbors of a word.
 */

#include "location-proj2.h"

Location::Location() {

    /* set default values */
    this->word          = "";
    this->iterationMode = this->CHANGE_LETTER;
    this->indexToChange = 0;
    this->nextLetter    = 'a';
}

void Location::iterationBegin(void) {

    /* default values */
    this->indexToChange = 0;
    this->iterationMode = this->CHANGE_LETTER;

    /* check if first letter is 'a' so doesn't go into infinite loop */
    if (this->word[this->indexToChange] == 'a') {
        this->nextLetter = 'b';
    } else {
        this->nextLetter = 'a';
    }
}

Location Location::iterationCurrent(void) const {
    Location loc(*this);

    /* update word depending on mode */
    switch (iterationMode) {
        case 0:
            /* change current letter to nextLetter */
            loc.word[this->indexToChange] = this->nextLetter;
            break;
        case 1:
            /* insert letter at index from 0 to len */
            loc.word.insert(loc.word.begin()+indexToChange, this->nextLetter);
            break;
        case 2:
            /* remove letter at index */
            loc.word.erase(this->indexToChange, 1);
            break;
    }
    return loc;
}

void Location::iterationAdvance(void) {
    switch (iterationMode) {
        case 0:

            /* update nextLetter */
            if (this->nextLetter < 'z') {
                this->nextLetter++;

                /* update next letter is same as letter at indexToChange */
                if (this->nextLetter == this->word[this->indexToChange]) {
                    this->nextLetter++;
                }

                /* set nextLetter back to default */
                if (this->nextLetter > 'z') {
                    this->nextLetter = 'a';
                    this->indexToChange++;
                }

            /* Set default value of nextLetter and inc index */
            } else if (this->indexToChange < this->word.size()) {
                this->nextLetter = 'a';
                this->indexToChange++;
            }

            /* If index is at len of word, we go to next iteration mode */
            if (this->indexToChange >= this->word.size()) {
                this->indexToChange = 0;
                this->nextLetter = 'a';
                this->iterationMode = this->INSERT_LETTER;
            }
            break;
        case 1:

            /* inc letter */
            if ( this->nextLetter < 'z') {
                this->nextLetter++;
            }

            /* inc index */
            else {
                this->nextLetter = 'a';
                this->indexToChange++;
            }

            /* goto next iteration mode if index passes len */
            if (this->indexToChange > this->word.size()) {
                this->indexToChange = 0;
                this->iterationMode = this->DELETE_LETTER;
            }
            break;
        case 2:

            /* inc index to delete */
            if (this->indexToChange < this->word.size() - 1) {
                this->indexToChange++;
            }

            /* no more char to delete, done */
            else {
                this->iterationMode = this->DONE;
            }
            break;
    }
}

bool Location::iterationDone(void) const {
    return (this->iterationMode == this->DONE);
}

bool Location::operator==(const Location &loc) const {
    return (this->word == loc.word);
}

ostream &operator<<(ostream &os, const Location &loc) {

    /* print the word */
    os << loc.word;

    return os;
}

istream &operator>>(istream &is, Location &loc) {

    /* read in word */
    is >> loc.word;

    return is;
}

bool Location::operator<(const Location &loc) const {
    return (this->word < loc.word);
}
