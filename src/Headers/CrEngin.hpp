#pragma once

#include "FileMngr.hpp"
#include "Descriptors.hpp"
#include "DevInit.hpp"
#include "Renderer.hpp"
#include "GCam.hpp"
#include "Simplesys.hpp"
#include "Lightsys.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <QTimer>

#include <QLabel>
#include <QLineEdit>
#include <QToolButton>
#include <QPushButton>
#include <QApplication>
#include <QTreeWidget>
#include <QDockWidget>
#include <QDragMoveEvent>

#include <QMenuBar>
#include <QMainwindow>
#include <DockManager.h>
#include <QStyledItemDelegate>
#include <QItemSelectionModel>

// std
#include <string>
#include <memory>
#include <vector>

namespace cre {

    class ChildSelectDelegate : public QStyledItemDelegate {
        Q_OBJECT
        Q_DISABLE_COPY(ChildSelectDelegate)
    public:
        explicit ChildSelectDelegate(QObject* parent = Q_NULLPTR) :QStyledItemDelegate(parent), m_selModel(Q_NULLPTR) {}
        void setSelectionModel(QItemSelectionModel* selModel) { m_selModel = selModel; }
        void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const Q_DECL_OVERRIDE {
            Q_ASSERT(index.isValid());
            QStyleOptionViewItem opt = option;
            initStyleOption(&opt, index);
            const QWidget* widget = option.widget;
            if (!(opt.state & QStyle::State_Selected) && m_selModel && m_selModel->model() == index.model()) {
                if (childrenSelected(index)) {
                    const QPalette::ColorGroup cg = (widget ? widget->isEnabled() : (opt.state & QStyle::State_Enabled)) ? QPalette::Normal : QPalette::Disabled;
                    QBrush darkHighLight = opt.palette.brush(cg, QPalette::Highlight);
                    const QColor oldCol = darkHighLight.color();
                    darkHighLight.setColor(QColor(oldCol.red() * 3 / 4, oldCol.green() * 3 / 4, oldCol.blue() * 3 / 4, oldCol.alpha()));
                    opt.backgroundBrush = darkHighLight;
                }
            }
            QStyle* style = widget ? widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
        }
    private:
        QItemSelectionModel* m_selModel;
        bool childrenSelected(const QModelIndex& index) const {
            Q_ASSERT(m_selModel);
            Q_ASSERT(m_selModel->model() == index.model());
            for (int i = 0, maxRow = index.model()->rowCount(index); i < maxRow; ++i) {
                for (int j = 0, maxCol = index.model()->columnCount(index); j < maxCol; ++j) {
                    const QModelIndex currIdx = index.model()->index(i, j, index);
                    if (m_selModel->isSelected(currIdx))
                        return true;
                    if (index.model()->hasChildren(currIdx)) {
                        if (childrenSelected(currIdx))
                            return true;
                    }
                }
            }
            return false;
        }
    };

    class IndentationDelegate : public QStyledItemDelegate {
        Q_OBJECT
            Q_DISABLE_COPY(IndentationDelegate)
    public:
        explicit IndentationDelegate(QObject* parent = Q_NULLPTR) :QStyledItemDelegate(parent), m_selModel(Q_NULLPTR) {}
        void setSelectionModel(QItemSelectionModel* selModel) { m_selModel = selModel; }
        void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const Q_DECL_OVERRIDE {
            QStyleOptionViewItem opt = option;
            //initStyleOption(&opt, index);
            if (index.column() == 0)
                opt.rect.adjust(opt.rect.height(), 0, 0, 0);
            QStyledItemDelegate::paint(painter, opt, index);
            const QWidget* widget = option.widget;
            if (index.column() == 0) {
                QStyleOptionViewItem branch;
                branch.rect = QRect(0, opt.rect.y(), opt.rect.height(), opt.rect.height());
                branch.state = option.state;
                const QWidget* widget = option.widget;
                QStyle* style = widget ? widget->style() : QApplication::style();
                style->drawPrimitive(QStyle::PE_IndicatorBranch, &branch, painter, widget);
            }
            //QStyle* style = widget ? widget->style() : QApplication::style();
            //style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
        }
    private:
        QItemSelectionModel* m_selModel;
    };

    class CreatorEngine : public QMainWindow
    {
    public:

        class SceneList : public QTreeWidget
        {
        public:

            SceneList(CreatorEngine* p, ads::CDockWidget* parent = nullptr);
            ~SceneList();

            SceneList(const SceneList&) = delete;
            SceneList& operator=(const SceneList&) = delete;

            QMenu* menuItem = new QMenu(this);
            QAction* delItem = menuItem->addAction("Delete");

            QMenu* menuEmpty = new QMenu(this);
            QMenu* menuLight = new QMenu("Add Light");

            QAction* mc = menuEmpty->addAction("Make Collection");
            QAction* pl = menuLight->addAction("Point Light");
            QAction* dl = menuLight->addAction("Directional Light");

            int mdfir = 0;

        private:
            CreatorEngine* Parent;

        protected:
            void mousePressEvent(QMouseEvent* event) override;
            void keyPressEvent(QKeyEvent* event) override;
            void dragMoveEvent(QDragMoveEvent* event) override;
        };

        class ObjProperties : public QTreeWidget
        {
        public:

            ObjProperties(CreatorEngine* p, ads::CDockWidget* parent = nullptr);
            ~ObjProperties();

            ObjProperties(const ObjProperties&) = delete;
            ObjProperties& operator=(const ObjProperties&) = delete;

            QWidget* obj_trans = new QWidget(this);

            QPushButton* xlock = new QPushButton(obj_trans);
            QPushButton* ylock = new QPushButton(this);
            QPushButton* zlock = new QPushButton(this);
            
            QMenu* menuItem = new QMenu(this);
            QAction* delItem = menuItem->addAction("Delete");

            QMenu* menuEmpty = new QMenu(this);
            QMenu* menuLight = new QMenu("Add Light");

            QAction* mc = menuEmpty->addAction("Make Collection");
            QAction* pl = menuLight->addAction("Point Light");
            QAction* dl = menuLight->addAction("Directional Light");

            int mdfir = 0;

        private:
            CreatorEngine* Parent;

            void lock(int axis, int mode);

        protected:
            void mousePressEvent(QMouseEvent* event) override;
            void keyPressEvent(QKeyEvent* event) override {};
        };

        class RenderScreen : public QWidget {
        public:

            RenderScreen(CreatorEngine* p, QMainWindow* parent = nullptr);
            ~RenderScreen();

            RenderScreen(const RenderScreen&) = delete;
            RenderScreen& operator=(const RenderScreen&) = delete;

            void run();
            void pauseRun();
            int rend = 0;

            std::string loadGameObject(QTreeWidgetItem* idx, std::string adrs);
            void createLight();

            //void deleteItems();
            void deleteModel(std::string data);
            void deleteLight(std::string data);
            void deleteCollection(QTreeWidgetItem* item);
            void selectItem(std::string data);

            std::unordered_set <std::string> selectedItems;

        private:

            void getPix(int cselect);
            void initrun();
            void prepare_for_compute(VkCommandBuffer commandBuffer);
            void prepare_for_render(VkCommandBuffer commandBuffer);

            void camRot_callBack(float xoffset, float yoffset);
            void objMov_callBack(float xoffset, float yoffset);
            void objRot_callBack(float xoffset, float yoffset);
            void objScl_callBack(float xoffset, float yoffset);

            CreatorEngine* Parent;

            CreCamera camera{};
            CreDevice creDevice{ 0, (void*)this->winId() };
            CreRenderer creRenderer{ creDevice };
            //CreRenderer outlineRenderer{ creDevice };

            int frameIndex;
            QTimer* timer = new QTimer(this);

            float frameTime = 0.0f;
            std::chrono::time_point<std::chrono::high_resolution_clock> currentTime = std::chrono::high_resolution_clock::now();

            bool c_move = false;
            bool grab = false;
            bool scale = false;
            bool rotate = false;
            bool xAxis = false;
            bool yAxis = false;
            bool zAxis = false;
            bool allAxis = true;
            float prevx = 0.f;
            float prevy = 0.f;

            glm::vec3 transv{ 0.f };
            glm::vec3 scalev{ 0.f };
            glm::vec3 rotatv{ 0.f };

            GlobalUbo globalUbo{};
            PixelSsbo pxlssbo{};
            
            //std::vector<float> b;

            std::vector<std::unique_ptr<CreBuffer>> demBuffers;
            std::vector<std::unique_ptr<CreBuffer>> uboBuffers;
            std::vector<std::unique_ptr<CreBuffer>> ssboBuffers;
            std::vector<std::unique_ptr<CreBuffer>> outlineBuffers;

            // note: order of declarations matters

            Coordinator gCoordinator;

            std::shared_ptr<SimpleRenderSystem> simpleRenderSystem;// = gCoordinator.RegisterSystem<SimpleRenderSystem>();
            std::shared_ptr<PointLightSystem> pointLightSystem;

            std::shared_ptr<CreModel> creModel;
            std::unique_ptr<CreDescriptorPool> compPool{};
            std::unique_ptr<CreDescriptorPool> globalPool{};
            std::unique_ptr<CreDescriptorPool> outlinePool{};
            std::unique_ptr<CreDescriptorSetLayout> compSetLayout{}; 
            std::unique_ptr<CreDescriptorSetLayout> outlineSetLayout{};
            std::unique_ptr<CreDescriptorSetLayout> globalSetLayout{};
            std::unique_ptr<CreDescriptorSetLayout> objectSetLayout{};

            std::vector<VkDescriptorSet> compDescriptorSets;
            std::vector<VkDescriptorSet> globalDescriptorSets;
            std::vector<VkDescriptorSet> outlineDescriptorSets;
            
            std::unique_ptr<CreImage> outlineTexture;

            unsigned int modelSize;
            unsigned int lightSize;
            
        protected:
            void mousePressEvent(QMouseEvent* event) override;
            void mouseMoveEvent(QMouseEvent* event) override;
            void mouseReleaseEvent(QMouseEvent* event) override;
            void keyPressEvent(QKeyEvent* event) override;
            void resizeEvent(QResizeEvent* event) override;
        };

        class codeEditor : public QLineEdit
        {
        public:
            codeEditor(ObjProperties* p, QWidget* parent = nullptr);
            ~codeEditor();

            codeEditor(const codeEditor&) = delete;
            codeEditor& operator=(const codeEditor&) = delete;

            QAction* resetAction = new QAction("&Reset", this);

        private:

            QToolButton* leftBtn = new QToolButton(this);
            QToolButton* rightBtn = new QToolButton(this);

            ObjProperties* Parent;
            void CrsrPosChanged(int w, int h);
            void changeVal(const QString);

        protected:
            void focusOutEvent(QFocusEvent* e) override;
            void mousePressEvent(QMouseEvent* event) override;
            void resizeEvent(QResizeEvent* event) override;
        };

        CreatorEngine(QWidget* parent = nullptr);
        ~CreatorEngine();

        RenderScreen app{ this, this };

        QMenuBar* menuBar = new QMenuBar(this);
        QMenu* fileMenu = new QMenu(menuBar);
        QMenu* editMenu = new QMenu(menuBar);
        QMenu* dockMenu = new QMenu(menuBar);

        QAction* exit_action = new QAction("&Exit", this);
        QAction* openFile = new QAction("&Import", this);
        //QAction* s_h_cntbrow = new QAction("&Content Browser", this);
        std::string on_select;
        std::vector<std::string> OIDS;

        //void itemSelector(const QItemSelection& selected, const QItemSelection& deselected);

    private:

        void file_open();
        QWidget* getTitleBar(ads::CDockWidget* docker, std::string name = "Scene Collection");
        void initSceneListDock(ads::DockWidgetArea d_area);
        void initItemPropsDock(ads::DockWidgetArea d_area, ads::CDockAreaWidget* prnt);
        void initCntntBrwsDock(ads::DockWidgetArea d_area);

        unsigned int currentItem;
        std::vector<std::string> getOIDS() { return OIDS; };

        /*///////////////////////////////*/
        // Dock manager
        ads::CDockManager* m_DockManager;
        /*///////////////////////////////*/
        // Scene Renderer
        ads::CDockWidget* renderDock = new ads::CDockWidget("Render Scene", this);
        // Scene Collection
        ads::CDockWidget* SceneListDock = new ads::CDockWidget("Scene Collection", this);
        // Item Properties
        ads::CDockWidget* ItemPropsDock = new ads::CDockWidget("Item Properties", this);
        // Content Browser
        ads::CDockWidget* CntntBrwsDock = new ads::CDockWidget("Content Browser", this);

        QString style;

        SceneList sceneitems{ this, SceneListDock };
        ObjProperties itemProperties{ this, ItemPropsDock };

        QWidget* cwidget = new QWidget(CntntBrwsDock);
        FlowLayout* flowLayout = new FlowLayout{ cwidget };

        void makeCollection();
        void newItem(std::string path, std::string name);

    };

}// CREATORENGINE_H

