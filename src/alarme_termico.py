class AlarmeTermico:
    def __init__(self) -> None:
        self._ligado = False

    def avaliar(self, temperatura: float) -> None:
        # Dois limiares distintos (histerese): entre 40 e 45 o estado anterior e preservado.
        if temperatura > 45:
            self._ligado = True
        elif temperatura < 40:
            self._ligado = False

    @property
    def ligado(self) -> bool:
        return self._ligado
