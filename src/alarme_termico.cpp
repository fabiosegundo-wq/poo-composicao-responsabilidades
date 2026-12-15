#include "alarme_termico.hpp"

void AlarmeTermico::avaliar(double temperatura) {
    // Dois limiares distintos (histerese): entre 40 e 45 o estado anterior e preservado.
    if (temperatura > 45.0) {
        ligado_ = true;
    } else if (temperatura < 40.0) {
        ligado_ = false;
    }
}

bool AlarmeTermico::estaLigado() const { return ligado_; }
