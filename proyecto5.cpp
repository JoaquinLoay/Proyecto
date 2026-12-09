#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// Muestra errores de presentacion de la interfaz de usuario
// ============================================================================
class PresentationUiException : public std::runtime_error {
public:
    explicit PresentationUiException(const std::string& mensaje)
        : std::runtime_error("Error de UI/Presentacion: " + mensaje) {}
};

// ============================================================================
// Pantallas que se pueden mostrar en el juego
// ============================================================================
enum class GameScreenState {
    MainMenu,
    InGame,
    PauseMenu,
    GameOver
};

class HUD { // info que se debe mostrar en la interfaz
private:
    GameScreenState screen_;
    int resources_;
    int baseHp_;
    int currentWave_;
    int totalWaves_;
    std::string feedbackMessage_;
    bool placementActive_;
    int selectedTowerType_;
    int cursorRow_;
    int cursorCol_;
    int estimatedCost_;

    void validateInvariants() const {
        if (resources_ < 0) {
            throw PresentationUiException("Los recursos no pueden ser negativos.");
        }
        if (baseHp_ < 0) {
            throw PresentationUiException("La vida de la base no puede ser negativa.");
        }
        if (currentWave_ < 0 || totalWaves_ <= 0) {
            throw PresentationUiException("Configuracion de oleadas invalida.");
        }
        if (estimatedCost_ < 0) {
            throw PresentationUiException("El costo estimado de la torre no puede ser negativo.");
        }
        if (placementActive_ && (selectedTowerType_ <= 0 || cursorRow_ < 0 || cursorCol_ < 0)) {
            throw PresentationUiException("Datos de seleccion de torre o coordenadas invalidos.");
        }
    }

public:
    HUD()
        : screen_(GameScreenState::MainMenu),
          resources_(0),
          baseHp_(100),
          currentWave_(0),
          totalWaves_(1),
          feedbackMessage_("Sistema de presentacion listo."),
          placementActive_(false),
          selectedTowerType_(0),
          cursorRow_(-1),
          cursorCol_(-1),
          estimatedCost_(0) {}

    HUD(GameScreenState screen,
                int resources,
                int baseHp,
                int Oleada,
                int totalOleada,
                std::string feedbackMessage,
                bool placementActive = false,
                int selectedTowerType = 0,
                int cursorRow = -1,
                int cursorCol = -1,
                int estimatedCost = 0)
        : screen_(screen),
          resources_(resources),
          baseHp_(baseHp),
          currentWave_(Oleada),
          totalWaves_(totalOleada),
          feedbackMessage_(std::move(feedbackMessage)),
          placementActive_(placementActive),
          selectedTowerType_(selectedTowerType),
          cursorRow_(cursorRow),
          cursorCol_(cursorCol),
          estimatedCost_(estimatedCost) {
        validateInvariants();
    }

    ~HUD() = default;

    void setGameState(GameScreenState screen, int resources, int baseHp, int currentWave, int totalWaves) {
        screen_ = screen;
        resources_ = resources;
        baseHp_ = baseHp;
        currentWave_ = currentWave;
        totalWaves_ = totalWaves;
        validateInvariants();
    }

    void setFeedbackMessage(std::string message) {
        feedbackMessage_ = std::move(message);
    }

    void setPlacementSelection(bool active, int towerType, int row, int col, int cost) {
        if (active) {
            if (towerType <= 0) {
                throw PresentationUiException("El tipo de torre debe ser mayor que 0.");
            }
            if (row < 0 || col < 0) {
                throw PresentationUiException("Las coordenadas de colocacion no pueden ser negativas.");
            }
            if (cost < 0) {
                throw PresentationUiException("El costo de la torre no puede ser negativo.");
            }
        }
        placementActive_ = active;
        selectedTowerType_ = active ? towerType : 0;
        cursorRow_ = active ? row : -1;
        cursorCol_ = active ? col : -1;
        estimatedCost_ = active ? cost : 0;
    }

    GameScreenState getScreen() const { return screen_; }
    int getResources() const { return resources_; }
    int getBaseHp() const { return baseHp_; }
    int getCurrentWave() const { return currentWave_; }
    int getTotalWaves() const { return totalWaves_; }
    const std::string& getFeedbackMessage() const { return feedbackMessage_; }
    bool isPlacementActive() const { return placementActive_; }
    int getSelectedTowerType() const { return selectedTowerType_; }
    int getCursorRow() const { return cursorRow_; }
    int getCursorCol() const { return cursorCol_; }
    int getEstimatedCost() const { return estimatedCost_; }

    
    HUD& operator+=(const std::string& extraDetail) {
        if (extraDetail.empty()) {
            return *this;
        }
        if (!feedbackMessage_.empty()) {
            feedbackMessage_ += " | ";
        }
        feedbackMessage_ += extraDetail;
        return *this;
    }

    bool operator==(const HUD& other) const {
        return screen_ == other.screen_ &&
               resources_ == other.resources_ &&
               baseHp_ == other.baseHp_ &&
               currentWave_ == other.currentWave_ &&
               totalWaves_ == other.totalWaves_ &&
               feedbackMessage_ == other.feedbackMessage_ &&
               placementActive_ == other.placementActive_ &&
               selectedTowerType_ == other.selectedTowerType_ &&
               cursorRow_ == other.cursorRow_ &&
               cursorCol_ == other.cursorCol_ &&
               estimatedCost_ == other.estimatedCost_;
    }

    friend std::ostream& operator<<(std::ostream& os, const HUD& snap) {
        os << "[HUD] Recursos: " << snap.resources_
           << " | Vida Base: " << snap.baseHp_
           << " | Oleada: " << snap.currentWave_ << "/" << snap.totalWaves_ << "\n"
           << "[MENSAJE] "
           << (snap.feedbackMessage_.empty() ? "Sin novedades." : snap.feedbackMessage_) << "\n";
        return os;
    }
};

// ============================================================================
// Plantilla generica
// ============================================================================
template <typename T>
class GenericLogList {
private:
    std::vector<T> items_;

public:
    GenericLogList() = default;
    ~GenericLogList() = default;

    void add(const T& item) {
        items_.push_back(item);
    }

    GenericLogList<T>& operator+=(const T& item) {
        items_.push_back(item);
        return *this;
    }

    std::size_t size() const {
        return items_.size();
    }

    bool empty() const {
        return items_.empty();
    }

    const std::vector<T>& items() const {
        return items_;
    }

    void clear() {
        items_.clear();
    }
};
// ============================================================================
// registro de problemas de integracion entre componentes
// ============================================================================
class IntegrationIssue {
private:
    std::string sourceMember_;
    std::string targetMember_;
    std::string description_;
    bool resolved_;

public:
    IntegrationIssue(std::string sourceMember,
                     std::string targetMember,
                     std::string description,
                     bool resolved = false)
        : sourceMember_(std::move(sourceMember)),
          targetMember_(std::move(targetMember)),
          description_(std::move(description)),
          resolved_(resolved) {
        if (sourceMember_.empty() || targetMember_.empty() || description_.empty()) {
            throw PresentationUiException("Los campos de una incidencia de integracion no pueden estar vacios.");
        }
    }

    ~IntegrationIssue() = default;

    void markResolved() { resolved_ = true; }
    bool isResolved() const { return resolved_; }

    friend std::ostream& operator<<(std::ostream& os, const IntegrationIssue& issue) {
        os << "[" << (issue.resolved_ ? "RESUELTO" : "PENDIENTE") << "] "
           << issue.sourceMember_ << " -> " << issue.targetMember_ << ": " << issue.description_;
        return os;
    }
};

// ============================================================================
// Componentes del HUD
// ============================================================================
class HudComponentBase {
private:
    std::string componentName_;
    bool visible_;

public:
    HudComponentBase(std::string componentName, bool visible = true)
        : componentName_(std::move(componentName)), visible_(visible) {}

    virtual ~HudComponentBase() = default;

    const std::string& getComponentName() const { return componentName_; }
    bool isVisible() const { return visible_; }
    void setVisible(bool visible) { visible_ = visible; }

    virtual void render(const HUD& snapshot, std::ostream& out) const = 0;
};

class MenuViewComponent : public HudComponentBase {
public:
    MenuViewComponent() : HudComponentBase("Vista de Menu", true) {}
    ~MenuViewComponent() override = default;

    void render(const HUD& snapshot, std::ostream& out) const override {
        if (!isVisible()) {
            return;
        }
        out << "[PANTALLA] ";
        switch (snapshot.getScreen()) {
            case GameScreenState::MainMenu:
                out << "MENU PRINCIPAL (1: Iniciar Partida, S: Salir)\n";
                break;
            case GameScreenState::InGame:
                out << "PARTIDA EN CURSO (T: Seleccionar Torre, M: Mover Cursor, C: Confirmar, P: Pausa)\n";
                break;
            case GameScreenState::PauseMenu:
                out << "PAUSA (R: Reanudar, M: Menu Principal)\n";
                break;
            case GameScreenState::GameOver:
                out << "FIN DE PARTIDA (R: Reiniciar, M: Menu Principal)\n";
                break;
        }
    }
};

class HudStatusComponent : public HudComponentBase {
public:
    HudStatusComponent() : HudComponentBase("HUD de Estado", true) {}
    ~HudStatusComponent() override = default;

    void render(const HUD& snapshot, std::ostream& out) const override {
        if (!isVisible()) {
            return;
        }
        out << snapshot;
    }
};

// ============================================================================
// clase que controla la visualizacion de la colocacion de torres y el cursor
// ============================================================================
class PlacementOverlayComponent : public HudComponentBase {
private:
    int gridRows_;
    int gridCols_;

public:
    PlacementOverlayComponent(int gridRows, int gridCols)
        : HudComponentBase("Indicador de Colocacion", true),
          gridRows_(gridRows),
          gridCols_(gridCols) {
        if (gridRows_ <= 0 || gridCols_ <= 0) {
            throw PresentationUiException("Las dimensiones del mapa para el indicador deben ser positivas.");
        }
    }

    ~PlacementOverlayComponent() override = default;

    void render(const HUD& snapshot, std::ostream& out) const override {
        if (!isVisible()) {
            return;
        }
        if (!snapshot.isPlacementActive()) {
            out << "[COLOCACION] Inactiva.\n";
            return;
        }

        int r = snapshot.getCursorRow();
        int c = snapshot.getCursorCol();
        bool insideGrid = (r >= 0 && r < gridRows_ && c >= 0 && c < gridCols_);
        bool enoughFunds = (snapshot.getResources() >= snapshot.getEstimatedCost());

        out << "[COLOCACION] Torre #" << snapshot.getSelectedTowerType()
            << " (Costo: " << snapshot.getEstimatedCost() << ") -> Casilla (" << r << ", " << c << ") "
            << (insideGrid ? "[DENTRO DEL MAPA]" : "[FUERA DEL MAPA]")
            << (enoughFunds ? " [FONDOS OK]" : " [FONDOS INSUFICIENTES]") << "\n";
    }
};

// ============================================================================
// gestion de la presentacon
// ============================================================================
class PresentationController {
private:
    int gridRows_;
    int gridCols_;

    // Composicion: el controlador posee el estado actual del HUD, componentes y registros
    HUD currentHud_;
    std::vector<std::unique_ptr<HudComponentBase>> components_;
    GenericLogList<std::string> reviewCases_;
    GenericLogList<IntegrationIssue> integrationIssues_;

    // Agregacion: referencia no propietaria a un snapshot externo (no se libera aqui)
    const HUD* observedExternalSnapshot_;

public:
    PresentationController(int gridRows, int gridCols, int initialResources, int initialBaseHp, int totalWaves)
        : gridRows_(gridRows),
          gridCols_(gridCols),
          currentHud_(GameScreenState::MainMenu,
                      initialResources,
                      initialBaseHp,
                      0,
                      totalWaves,
                      "Menu principal listo."),
          components_(),
          reviewCases_(),
          integrationIssues_(),
          observedExternalSnapshot_(nullptr) {
        if (gridRows_ <= 0 || gridCols_ <= 0) {
            throw PresentationUiException("Las dimensiones del tablero deben ser mayores que cero.");
        }
        if (initialBaseHp <= 0) {
            throw PresentationUiException("La vida inicial de la base debe ser mayor que cero.");
        }

        components_.push_back(std::make_unique<MenuViewComponent>());
        components_.push_back(std::make_unique<HudStatusComponent>());
        components_.push_back(std::make_unique<PlacementOverlayComponent>(gridRows_, gridCols_));

        loadDefaultReviewCases();
    }

    ~PresentationController() = default;

    // Agregacion no propietaria
    void attachExternalSnapshot(const HUD* externalSnapshot) {
        observedExternalSnapshot_ = externalSnapshot;
    }

    void loadDefaultReviewCases() {
        reviewCases_.clear();
        reviewCases_ += "1. Inicio en menu principal y transicion a partida/oleada 1.";
        reviewCases_ += "2. Apoyo con Integrante 4 al seleccionar casilla y solicitar compra de torre.";
        reviewCases_ += "3. Retroalimentacion en HUD ante casilla ocupada/sendero o recursos insuficientes.";
        reviewCases_ += "4. Actualizacion de vida de la base, avance de oleadas y estado de fin de partida.";
        reviewCases_ += "5. Revisión de errores de rango/estado y cierre limpio sin fugas de memoria.";
    }
// actualiza pantalla y datos del HUD
    void syncGameState(GameScreenState screen, int resources, int baseHp, int currentWave, int totalWaves) {
        currentHud_.setGameState(screen, resources, baseHp, currentWave, totalWaves);
    }
// reemplaza el mensaje del HUD
    void postFeedback(const std::string& message) {
        currentHud_.setFeedbackMessage(message);
    }
// agrega texto al mensaje de feedback
    void appendFeedback(const std::string& detail) {
        currentHud_ += detail;
    }

// seleccion de casilla y torre
    void selectTowerAndCursor(int towerType, int row, int col, int estimatedCost) {
        if (row < 0 || row >= gridRows_ || col < 0 || col >= gridCols_) {
            throw PresentationUiException("Coordenadas (" + std::to_string(row) + ", " +
                                          std::to_string(col) + ") fuera del tablero.");
        }
        currentHud_.setPlacementSelection(true, towerType, row, col, estimatedCost);
        if (currentHud_.getResources() < estimatedCost) {
            currentHud_ += "Advertencia: recursos insuficientes para el costo estimado (" +
                           std::to_string(estimatedCost) + ").";
        } else {
            currentHud_ += "Listo para confirmar colocacion con Integrante 4.";
        }
    }
// solicita construccion de torre y procesa la respuesta
    bool requestBuildAtCursor(bool (*buildCallback)(int towerType, int row, int col, std::string& outMsg)) {
        if (!currentHud_.isPlacementActive()) {
            throw PresentationUiException("No hay una seleccion de torre activa para confirmar.");
        }
        if (buildCallback == nullptr) {
            throw PresentationUiException("El callback de construccion hacia Integrante 4 es nulo.");
        }

        std::string callbackMsg;
        bool built = buildCallback(currentHud_.getSelectedTowerType(), // conecta el controlador con la logica de economia/construccion de torres
                                   currentHud_.getCursorRow(),
                                   currentHud_.getCursorCol(),
                                   callbackMsg);

        currentHud_.setPlacementSelection(false, 0, -1, -1, 0);
        currentHud_.setFeedbackMessage(
            callbackMsg.empty() ? (built ? "Torre colocada." : "No se pudo colocar la torre.") : callbackMsg);
        return built;
    }
// agrega caso de revision al registro
    void addReviewCase(const std::string& reviewCase) {
        if (reviewCase.empty()) {
            throw PresentationUiException("El caso de revision no puede estar vacio.");
        }
        reviewCases_ += reviewCase;
    }
// registra incidencias
    void addIntegrationIssue(const IntegrationIssue& issue) {
        integrationIssues_ += issue;
    }
// dibuja lo necesario  
    void renderAll(std::ostream& out) const {
        out << "\n============================================================\n";
        for (const auto& comp : components_) {
            if (comp != nullptr) {
                comp->render(currentHud_, out);
            }
        }
        if (observedExternalSnapshot_ != nullptr) {
            out << "[OBSERVADOR EXTERNO AGREGADO]\n" << *observedExternalSnapshot_;
        }
        out << "============================================================\n";
    }
// imprime los casos de pueba e incidencias 
    void printReviewAndIssuesReport(std::ostream& out) const {
        out << "\n--- Casos de Revision de Partida Completa ---\n";
        for (const auto& c : reviewCases_.items()) {
            out << "  * " << c << "\n";
        }

        out << "\n--- Registro de Problemas de Integracion ---\n";
        if (integrationIssues_.empty()) {
            out << "  Sin incidencias registradas.\n";
        } else {
            for (const auto& issue : integrationIssues_.items()) {
                out << "  * " << issue << "\n";
            }
        }
        out << "----------------------------------------------\n";
    }
};

// ============================================================================
// simulacion de construccion de torre 
// ============================================================================
static bool mockEconomyBuildCallback(int towerType, int row, int col, std::string& outMsg) {
    if (row == 1 && col == 1) {
        outMsg = "Rechazado por Integrante 4: casilla (" + std::to_string(row) + "," +
                 std::to_string(col) + ") pertenece al sendero.";
        return false;
    }
    outMsg = "Confirmado por Integrante 4: torre #" + std::to_string(towerType) +
             " construida en (" + std::to_string(row) + ", " + std::to_string(col) + ").";
    return true;
}

int main() {
    try {
        HUD referenceSnapshot(
            GameScreenState::MainMenu, 250, 100, 0, 5, "Snapshot inicial de referencia.");

        PresentationController controller(8, 10, 250, 100, 5);
        controller.attachExternalSnapshot(&referenceSnapshot);
        controller.renderAll(std::cout);

        // Inicio de partida y oleada 1
        controller.syncGameState(GameScreenState::InGame, 250, 100, 1, 5);
        controller.postFeedback("Oleada 1 iniciada.");
        controller.appendFeedback("Selecciona una torre para defender la base.");
        controller.renderAll(std::cout);

        // Seleccion valida y confirmacion correcta de construccion
        controller.selectTowerAndCursor(1, 3, 5, 100);
        controller.renderAll(std::cout);
        controller.requestBuildAtCursor(&mockEconomyBuildCallback);
        controller.syncGameState(GameScreenState::InGame, 150, 100, 1, 5);
        controller.renderAll(std::cout);

        // Intento sobre casilla de sendero
        controller.selectTowerAndCursor(2, 1, 1, 120);
        bool okInvalid = controller.requestBuildAtCursor(&mockEconomyBuildCallback);
        if (!okInvalid) {
            controller.addIntegrationIssue(IntegrationIssue(
                "Integrante 5 (UI)",
                "Integrante 4 (Construccion/Economia)",
                "Verificar formato del mensaje de rechazo cuando la casilla es parte del sendero.",
                false));
        }
        controller.renderAll(std::cout);

        // Control de excepcion por coordenada fuera de rango
        try {
            controller.selectTowerAndCursor(1, 20, 20, 100);
        } catch (const PresentationUiException& ex) {
            controller.postFeedback(ex.what());
        }

        // Fin de partida
        controller.syncGameState(GameScreenState::GameOver, 150, 0, 5, 5);
        controller.postFeedback("La base llego a 0 de vida. Fin de partida.");
        controller.renderAll(std::cout);

        controller.printReviewAndIssuesReport(std::cout);

    } catch (const std::exception& ex) {
        std::cerr << "Error no controlado en presentacion: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
// :3