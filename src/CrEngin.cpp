#include "CrEngin.hpp"

#include <QWidget>
#include <QFileDialog>
#include <QScrollArea>
#include <QInputDialog>
#include <qsizepolicy.h>
#include <DockAreaWidget.h>

namespace cre {

    CreatorEngine::CreatorEngine(QWidget* parent) : QMainWindow(parent) {
        
        ads::CDockManager::setConfigFlag(ads::CDockManager::FocusHighlighting, true);
        //ads::CDockManager::setConfigFlag(ads::CDockManager::RetainTabSizeWhenCloseButtonHidden, true);
        ads::CDockManager::setConfigFlag(ads::CDockManager::FloatingContainerHasWidgetTitle, true);
        ads::CDockManager::setConfigFlag(ads::CDockManager::FloatingContainerHasWidgetIcon, true);
        //ads::CDockManager::setConfigFlag(ads::CDockManager::DockAreaDynamicTabsMenuButtonVisibility, false);
        ads::CDockManager::setConfigFlag(ads::CDockManager::DragPreviewIsDynamic, true);
        ads::CDockManager::setConfigFlag(ads::CDockManager::DragPreviewShowsContentPixmap, false);
        ads::CDockManager::setConfigFlag(ads::CDockManager::DragPreviewHasWindowFrame, false);
        ads::CDockManager::setAutoHideConfigFlags(ads::CDockManager::DefaultAutoHideConfig);
        
        menuBar->setStyleSheet("background-color: rgb(30, 30, 30); color: rgb(180, 180, 180);");
        fileMenu = menuBar->addMenu("File");
        editMenu = menuBar->addMenu("Edit");
        dockMenu = menuBar->addMenu("Dock");

        exit_action->setShortcut(Qt::Key_Q | Qt::CTRL);
        openFile->setStatusTip("Close Application");
        connect(exit_action, SIGNAL(triggered()), this, SLOT(close()));
        fileMenu->addAction(exit_action);

        fileMenu->addSeparator();

        openFile->setShortcut(Qt::Key_O | Qt::CTRL);
        openFile->setStatusTip("Open File");
        connect(openFile, &QAction::triggered, this, [=]() { file_open(); });
        fileMenu->addAction(openFile);

        menuBar->setNativeMenuBar(true);
        this->setMenuBar(menuBar);

        for (std::string i : OIDS) {
            QTreeWidgetItem* item = new QTreeWidgetItem(&sceneitems);
            item->setText(0, QString::fromStdString("UnKnown"));
        }
        //////////////////////////////////////////
        ////////// Dock Managet Initialization
        QSizePolicy a = QSizePolicy::QSizePolicy();
        a.setVerticalPolicy(a.MinimumExpanding);
        
        m_DockManager = new ads::CDockManager(this);
        m_DockManager->setSizePolicy(a);
        
        renderDock->setWidget(&app);
        renderDock->setStyleSheet("border-radius: 5px;");
        renderDock->setMinimumSize(400, 400);
        renderDock->setMinimumSizeHintMode(ads::CDockWidget::MinimumSizeHintFromContent);

        ads::CDockAreaWidget* CentralDockArea = m_DockManager->setCentralWidget(renderDock);
        CentralDockArea->setAllowedAreas(ads::DockWidgetArea::OuterDockAreas);
        //CentralDockArea->setStyleSheet("border-radius: 5px;");
        initSceneListDock(ads::RightDockWidgetArea);
        initCntntBrwsDock(ads::BottomDockWidgetArea);
        /////////////////////////////////////////////
        QFile styleFile = QFile("qdmanage.qss");
        styleFile.open(QFile::ReadOnly);
        style = QString(styleFile.readAll());
        m_DockManager->setStyleSheet(style);
        qDebug() << "So far good ..." << "\n";
        
    }

    CreatorEngine::~CreatorEngine() { m_DockManager->deleteLater(); }

    void CreatorEngine::initSceneListDock(ads::DockWidgetArea d_area) {
        //QWidget* widget = getTitleBar(SceneListDock, "Scene Collection");

        SceneListDock->setStyleSheet("background-color: rgba(0,0,0,1); color: rgb(30, 30, 30); border-radius: 5px;");
        SceneListDock->setWindowFlags(Qt::FramelessWindowHint);
        SceneListDock->setWidget(&sceneitems);
        sceneitems.setAnimated(true);
        //sceneitems.setIndentation(0);
        ads::CDockAreaWidget* iSLD = m_DockManager->addDockWidget(d_area, SceneListDock);
        dockMenu->addAction(SceneListDock->toggleViewAction());

        initItemPropsDock(ads::BottomDockWidgetArea, iSLD);
    }

    void CreatorEngine::initItemPropsDock(ads::DockWidgetArea d_area, ads::CDockAreaWidget* prnt) {
        //QWidget* widget = getTitleBar(ItemPropsDock, "Item Properties");

        //QWidget* body = new QWidget(ItemPropsDock);

        //ItemPropsDock->setTitleBarWidget(widget);
        ItemPropsDock->setWidget(&itemProperties);
        ItemPropsDock->setStyleSheet("background-color: rgba(0,0,0,1); color: rgb(30, 30, 30); border-radius: 5px;");
        ItemPropsDock->setWindowFlags(Qt::FramelessWindowHint);
        ItemPropsDock->setMinimumSizeHintMode(ads::CDockWidget::MinimumSizeHintFromContent);
        ads::CDockAreaWidget* iTPD = m_DockManager->addDockWidget(d_area, ItemPropsDock, prnt);

        dockMenu->addAction(ItemPropsDock->toggleViewAction());
    }

    void CreatorEngine::initCntntBrwsDock(ads::DockWidgetArea d_area) {
        //QWidget* widget = getTitleBar(CntntBrwsDock, "Content Browser");

        cwidget->setStyleSheet("background-color: black; color: rgb(30, 30, 30);");
        
        flowLayout->addWidget(new QPushButton("Short"));
        flowLayout->addWidget(new QPushButton("Longer"));
        flowLayout->addWidget(new QPushButton("Different text"));
        flowLayout->addWidget(new QPushButton("More text"));
        flowLayout->addWidget(new QPushButton("Even longer button text"));

        QPixmap myPix;
        if (!myPix.load("Icons/music.png")) {
            qWarning("Failed to load");
        }
        QLabel* lab = new QLabel("Nose cut..");
        lab->setPixmap(myPix);
        flowLayout->addWidget(lab);

        cwidget->setLayout(flowLayout);
        
        //CntntBrwsDock->setTitleBarWidget(widget);
        QScrollArea* scrollArea = new QScrollArea(CntntBrwsDock);
        scrollArea->setBackgroundRole(QPalette::Dark);
        scrollArea->setWidgetResizable(true);
        scrollArea->setWidget(cwidget);
        
        CntntBrwsDock->setWidget(scrollArea);
        CntntBrwsDock->setWindowFlags(Qt::FramelessWindowHint);
        CntntBrwsDock->setMinimumSizeHintMode(ads::CDockWidget::MinimumSizeHintFromContent);
        
        ads::CDockAreaWidget* iCBD = m_DockManager->addDockWidget(d_area, CntntBrwsDock);
        CntntBrwsDock->toggleViewAction()->setShortcut(Qt::Key_Space | Qt::CTRL);
        CntntBrwsDock->toggleViewAction()->setStatusTip("Show/Hide Content Browser");
        dockMenu->addAction(CntntBrwsDock->toggleViewAction());

    }

    QWidget* CreatorEngine::getTitleBar(ads::CDockWidget* docker, std::string name) {

        /*
        QLabel* l = new QLabel();
        l->setWordWrap(true);
        l->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        l->setText("Lorem ipsum dolor sit amet, consectetuer adipiscing elit. ");
        m_DockManager->addDockWidget(ads::RightDockWidgetArea, DockWidget1);

        */
        QWidget* body = new QWidget(docker);
        QHBoxLayout* layout = new QHBoxLayout(body);
        QPushButton* btn_close = new QPushButton("x", docker);
        QPushButton* btn_max = new QPushButton("+", docker);
        QLabel* title = new QLabel(QString::fromStdString(name), docker);

        body->setStyleSheet("background-color: rgba(34,34,34, 255);");

        layout->setContentsMargins(0, 0, 0, 0);

        title->setStyleSheet("background-color: rgba(69,69,69,255); border-radius: 10px;");
        int btn_size = 20;

        connect(btn_close, SIGNAL(clicked()), docker, SLOT(close()));
        btn_close->setFixedSize(btn_size, btn_size);
        btn_close->setStyleSheet("background-color: red; border-radius: 10px");

        connect(btn_max, SIGNAL(clicked()), docker, SLOT(showMaximized()));
        btn_max->setFixedSize(btn_size, btn_size);
        btn_max->setStyleSheet("background-color: gray; border-radius: 10px");

        title->setFixedHeight(35);
        title->setAlignment(Qt::AlignCenter);
        layout->addWidget(title);

        layout->addWidget(btn_max);
        layout->addWidget(btn_close);
        body->setLayout(layout);

        return body;
    }

    void CreatorEngine::file_open() {

        QString filters("Music files (*.mp3);;Text files (*.txt);;All files (*.*)");
        QString defaultFilter("3D Object(*.obj)");
        QString adrs = QFileDialog::getOpenFileName(this, "Open File", " / ", defaultFilter);

        if (!adrs.isEmpty()) {
            bool ok;
            QString n = QInputDialog::getText(this, "Input Dialog", "Enter a name for the importing object : ",
                QLineEdit::Normal, "Untitled", &ok, Qt::Popup);

            if (ok && !n.isEmpty()) {
                newItem(adrs.toStdString(), n.toStdString());
            }
        }
    }

    void CreatorEngine::makeCollection() {
        QTreeWidgetItem* item = new QTreeWidgetItem(&sceneitems);
        item->setText(0, "Untitled Collection");
        item->setData(0, 11, "Collection");
        //sceneitems.invisibleRootItem()->addChild(item);
    }

    void CreatorEngine::newItem(std::string path, std::string name) {

        QTreeWidgetItem* item = new QTreeWidgetItem(&sceneitems);
        sceneitems.invisibleRootItem()->addChild(item);

        std::string data = app.loadGameObject(item, path);
        OIDS.push_back(data);

        data = "M" + data;
        item->setData(0, 11, QString::fromStdString(data));
        item->setText(0, QString::fromStdString(name));

        sceneitems.clearSelection();
        item->setSelected(true);
    }

    CreatorEngine::SceneList::SceneList(CreatorEngine* p, ads::CDockWidget* parent) : QTreeWidget(parent), Parent(p) {
        this->setHeaderHidden(true);
        this->setDragDropMode(QAbstractItemView::InternalMove);
        this->setAlternatingRowColors(true);
        this->setContextMenuPolicy(Qt::CustomContextMenu);
        this->setStyleSheet("show-decoration-selected: 1;paint-alternating-row-colors-for-empty-area: 1;color: rgba(184,184,184,255); alternate-background-color: rgba(58,58,58,255); background-color:rgba(53,53,53,255);");
        this->setSelectionMode(QAbstractItemView::SelectionMode(3));
        this->setEditTriggers(QAbstractItemView::DoubleClicked);

        menuEmpty->addMenu(menuLight);

        ChildSelectDelegate* deleg = new ChildSelectDelegate(this);
        deleg->setSelectionModel(this->selectionModel());
        this->setItemDelegate(deleg);

        QObject::connect(this->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this](const QItemSelection& selected, const QItemSelection& deselected)->void {

            if (mdfir == 2) {
                const QModelIndexList itemSelectionIdx = selected.indexes();
                for (const QModelIndex& idx : itemSelectionIdx) {
                    std::string data = this->itemFromIndex(idx)->data(0, 11).toString().toStdString();
                    if (data != "Collection") Parent->app.selectItem(data.erase(0, 1));
                }

                this->mdfir = 0;
            }
            });

        this->expandAll();

    }

    CreatorEngine::SceneList::~SceneList() {};

    void CreatorEngine::SceneList::dragMoveEvent(QDragMoveEvent* event) {
        QTreeWidgetItem* prnt = this->itemFromIndex(this->indexAt(event->pos()));
        if (prnt) {
            if (prnt->data(0, 11) == "Collection") {
                event->accept();
            }
            else {
                event->ignore();
                return;
            }
        }
        else {
            event->accept();
        }
    };

    void CreatorEngine::SceneList::mousePressEvent(QMouseEvent* event) {

        QModelIndex index = this->indexAt(event->pos());

        if (event->button() == Qt::LeftButton) {
            if (index.isValid()) {
                QTreeWidgetItem* item = this->itemAt(event->pos());
                if (item->data(0, 11).toString().toStdString() == "Collection") {}
                else {
                    if (event->modifiers() == Qt::ControlModifier) {
                        std::string data = item->data(0, 11).toString().toStdString().erase(0, 1);
                        Parent->app.selectItem(data);
                    }
                    else if (event->modifiers() == Qt::ShiftModifier) { mdfir = 2; }
                    else {
                        Parent->app.selectedItems.clear();
                        Parent->app.rend = 2;
                        Parent->app.run();
                        std::string data = item->data(0, 11).toString().toStdString().erase(0, 1);
                        Parent->app.selectItem(data);
                    }
                    for (QModelIndex parIdx = index.parent(); parIdx.isValid(); parIdx = parIdx.parent()) {
                        this->update(parIdx);
                    }
                }
            }
            else {
                Parent->app.selectedItems.clear();
                Parent->app.rend = 2;
                Parent->app.run();
            }
        }
        else if (event->button() == Qt::RightButton) {
            if (index.isValid()) {

                QTreeWidgetItem* item = this->itemAt(event->pos());
                std::string data = item->data(0, 11).toString().toStdString();
                QAction* action = menuItem->exec(this->mapToGlobal(event->pos()));

                if (action == delItem) {
                    Parent->app.pauseRun();
                    if (data == "Collection") { Parent->app.deleteCollection(item); }
                    else if (data.at(0) == *"M") Parent->app.deleteModel(data.erase(0, 1));
                    else Parent->app.deleteLight(data.erase(0, 1));
                }
            }
            else {
                QAction* action = menuEmpty->exec(this->mapToGlobal(event->pos()));
                if (action == mc) { Parent->makeCollection(); }
                else if (action == pl) {
                    bool ok;
                    QString n = QInputDialog::getText(this, "Input Dialog", "Enter your name : ",
                        QLineEdit::Normal, "Untitled", &ok, Qt::Popup);
                    if (ok && !n.isEmpty()) {
                        std::cout << n.toStdString() << std::endl;
                        QTreeWidgetItem* item = new QTreeWidgetItem(this);
                        this->invisibleRootItem()->addChild(item);
                        item->setData(0, 11, QString::fromStdString("Light"));
                        item->setText(0, n);

                        this->clearSelection();
                        item->setSelected(true);
                    }
                }
                else if (action == dl) {
                    bool ok;
                    QString n = QInputDialog::getText(this, "Input Dialog", "Enter your name : ",
                        QLineEdit::Normal, "Untitled", &ok, Qt::Popup);
                    if (ok && !n.isEmpty()) {
                        std::cout << n.toStdString() << std::endl;
                        QTreeWidgetItem* item = new QTreeWidgetItem(this);
                        this->invisibleRootItem()->addChild(item);
                        item->setData(0, 11, QString::fromStdString("Light"));
                        item->setText(0, n);

                        this->clearSelection();
                        item->setSelected(true);
                    }
                }
            }
        }
        QTreeWidget::mousePressEvent(event);
    }

    void CreatorEngine::SceneList::keyPressEvent(QKeyEvent* event) {
        if (event->key() == Qt::Key_Delete) {
            Parent->app.pauseRun();
            for (QTreeWidgetItem* i : this->selectedItems()) {
                std::string data = i->data(0, 11).toString().toStdString();
                if (data == "Collection") { Parent->app.deleteCollection(i); }
                else if (data.at(0) == *"M") Parent->app.deleteModel(data.erase(0, 1));
                else Parent->app.deleteLight(data.erase(0, 1));
            }
        }
    }

    CreatorEngine::ObjProperties::ObjProperties(CreatorEngine* p, ads::CDockWidget* parent) : QTreeWidget(parent), Parent(p) {
        this->setHeaderHidden(true);
        this->setContextMenuPolicy(Qt::CustomContextMenu);
        this->setStyleSheet("show-decoration-selected: 1;paint-alternating-row-colors-for-empty-area: 1;color: rgba(184,184,184,255); alternate-background-color: rgba(58,58,58,255); background-color:rgba(53,53,53,255);");
        this->setSelectionMode(QAbstractItemView::NoSelection);
        this->setIndentation(0);
        
        //menuEmpty->addMenu(menuLight);

        IndentationDelegate* deleg = new IndentationDelegate(this);
        deleg->setSelectionModel(this->selectionModel());
        this->setItemDelegate(deleg);
        
        QTreeWidgetItem* item = new QTreeWidgetItem(this);
        item->setText(0, "Transforms");
        //item->setFont();
        item->setData(0, 11, "Collection");

        QTreeWidgetItem* item1 = new QTreeWidgetItem(item);
        obj_trans->setStyleSheet("background: rgba(40,40,40,255);");

        QVBoxLayout* lv = new QVBoxLayout(obj_trans);
        QHBoxLayout* lh = new QHBoxLayout(obj_trans);
        obj_trans->setLayout(lv);
        lv->addLayout(lh);
        lh->setAlignment(Qt::AlignRight);
        lh->setSizeConstraint(QLayout::SetNoConstraint);

        QLabel* lb = new QLabel("     Location X", obj_trans);
        lh->addWidget(lb, Qt::AlignLeft);
        
        codeEditor* loc_x = new codeEditor(this, obj_trans);
        lh->addWidget(loc_x, Qt::AlignCenter);

        QPixmap pixmapl("Icons/open-lock.png");
        xlock->setIcon(QIcon(pixmapl));
        xlock->setCursor(Qt::ArrowCursor);
        xlock->setStyleSheet("QToolButton { background: rgba(0, 0, 0, 0); border: none; padding: 0px; }");
        lh->addWidget(xlock, Qt::AlignRight);
        
        this->setItemWidget(item1, 0, obj_trans);
        connect(obj_trans, SIGNAL(clicked()), this, SLOT(close()));
        
        this->collapseAll();

    }

    CreatorEngine::ObjProperties::~ObjProperties() {};

    void CreatorEngine::ObjProperties::lock(int x, int mode) {
        if (x == 0) {
            //x value
            if (mode == 0) {
                //trans
            }
            else if (mode == 1) {
                //rotate
            }
            else {
                //scale
            }
        }
        else if (x == 1) {
            //y value
            if (mode == 0) {
                //trans
            }
            else if (mode == 1) {
                //rotate
            }
            else {
                //scale
            }
        }
        else if (x == 2) {
            //z value
            if (mode == 0) {
                //trans
            }
            else if (mode == 1) {
                //rotate
            }
            else {
                //scale
            }
        }
        else {
            //all value
            if (mode == 0) {
                //trans
            }
            else if (mode == 1) {
                //rotate
            }
            else {
                //scale
            }
        }
    }

    void CreatorEngine::ObjProperties::mousePressEvent(QMouseEvent* event) {

        QModelIndex index = this->indexAt(event->pos());
        bool last_state = isExpanded(index);
        QTreeWidget::mousePressEvent(event);
        if (index.isValid() && last_state == isExpanded(index))
            setExpanded(index, !last_state);
    }

    CreatorEngine::codeEditor::codeEditor(ObjProperties* p, QWidget* parent) : QLineEdit(parent), Parent(p) {
        this->setValidator(new QDoubleValidator(999999, 999999, 6));
        this->setStyleSheet("background: rgba(90,90,90,255); qproperty-frame: false; border: none;");
        this->setText("0.000000");
        this->setTextMargins(10, 0, 10, 0);
        this->setCursor(Qt::SizeHorCursor);
        
        QDoubleValidator testVal(-999999, 999999, 6, this);
        this->setValidator(&testVal);

        QPixmap pixmapl("Icons/chevron-arrow-left.png");
        leftBtn->setIcon(QIcon(pixmapl));
        leftBtn->setIconSize(QSize(10, 15));
        leftBtn->setCursor(Qt::ArrowCursor);
        leftBtn->setStyleSheet("QToolButton { background: rgba(0, 0, 0, 0); border: none; padding: 0px; }");

        QPixmap pixmapr("Icons/chevron-arrow-right.png");
        rightBtn->setIcon(QIcon(pixmapr));
        rightBtn->setIconSize(QSize(10, 15));
        rightBtn->setCursor(Qt::ArrowCursor);
        rightBtn->setStyleSheet("QToolButton { background: rgba(0, 0, 0, 0); border: none; padding: 0px; }");
        
        int frameWidth = this->style()->pixelMetric(QStyle::PM_DefaultFrameWidth);
        rightBtn->move(this->rect().right(), 0);
        this->setMaximumHeight(std::max(20, frameWidth + 2));

        resetAction->setShortcut(Qt::Key_Backspace);
        this->addAction(resetAction);

        connect(leftBtn, SIGNAL(clicked()), this, SLOT(clear()));
        connect(rightBtn, SIGNAL(clicked()), this, SLOT(clear()));
        connect(this, SIGNAL(textChanged(const QString&)), this, SLOT(changeVal(const QString&)));
        connect(this, SIGNAL(cursorPositionChanged(int, int)), this, SLOT(CrsrPosChanged(int, int)));
        connect(resetAction, &QAction::triggered, this, [=]() { this->setText("0.000000"); });
        //clearButton->hide();

    }

    CreatorEngine::codeEditor::~codeEditor() {}

    void CreatorEngine::codeEditor::resizeEvent(QResizeEvent* event) {
        int frameWidth = this->style()->pixelMetric(QStyle::PM_DefaultFrameWidth);
        rightBtn->move(this->rect().right() - frameWidth - rightBtn->width()/2 - 4, 0);
    }

    void CreatorEngine::codeEditor::changeVal(const QString) {

    }

    void CreatorEngine::codeEditor::focusOutEvent(QFocusEvent* e) {
        
        this->setCursor(Qt::SizeHorCursor);
        if (this->text().isEmpty()) this->setText("0.000000");
        QLineEdit::focusOutEvent(e);
        setCursorPosition(0);
    }

    void CreatorEngine::codeEditor::mousePressEvent(QMouseEvent* event) {
        if (event->button() == Qt::LeftButton) this->setCursor(Qt::ArrowCursor);
    }
    
    void CreatorEngine::codeEditor::CrsrPosChanged(int w, int h) {
        std::cout << "there we go......" << "\n";
        if (!hasFocus())
            setCursorPosition(0);
    }

    CreatorEngine::RenderScreen::RenderScreen(CreatorEngine* p, QMainWindow* parent) : QWidget(parent), Parent(p) {
        
        this->setWindowTitle("Creator Engine");
        this->setMouseTracking(true);
        this->setFocusPolicy(Qt::StrongFocus);

        gCoordinator.Init();
        gCoordinator.RegisterComponent<components::TreeID>();
        gCoordinator.RegisterComponent<components::Light>();
        gCoordinator.RegisterComponent<components::Transform>();
        gCoordinator.RegisterComponent<components::entity_buffer>();
        gCoordinator.RegisterComponent<components::ObjectUniformData>();
        simpleRenderSystem = gCoordinator.RegisterSystem<SimpleRenderSystem>();
        pointLightSystem = gCoordinator.RegisterSystem<PointLightSystem>();

        Signature simple_sign;

        simple_sign.set(gCoordinator.GetComponentType<components::TreeID>());
        simple_sign.set(gCoordinator.GetComponentType<components::Transform>());
        simple_sign.set(gCoordinator.GetComponentType<components::entity_buffer>());
        simple_sign.set(gCoordinator.GetComponentType<components::ObjectUniformData>());
        gCoordinator.SetSystemSignature<SimpleRenderSystem>(simple_sign);

        Signature light_sign;

        light_sign.set(gCoordinator.GetComponentType<components::Light>());
        light_sign.set(gCoordinator.GetComponentType<components::Transform>());
        gCoordinator.SetSystemSignature<PointLightSystem>(light_sign);

        creRenderer.init(width(), height());
        //outlineRenderer

        compPool = CreDescriptorPool::Builder(creDevice)
            .setMaxSets(CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, 1)
            .build();

        outlinePool = CreDescriptorPool::Builder(creDevice)
            .setMaxSets(CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .build();
        
        globalPool = CreDescriptorPool::Builder(creDevice)
            .setMaxSets(CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .build();

        createLight();

        initrun();

        connect(timer, &QTimer::timeout, this, [=]() { run(); });
        timer->start();
    }

    CreatorEngine::RenderScreen::~RenderScreen() {
        timer->stop();
        pauseRun();
        vkDestroyPipelineLayout(creDevice.device(), pointLightSystem->getpipelineLayout(), nullptr);
        vkDestroyPipelineLayout(creDevice.device(), simpleRenderSystem->getpipelineLayout(), nullptr);
        vkDestroyPipelineLayout(creDevice.device(), simpleRenderSystem->getComppipelineLayout(), nullptr);
        vkDestroyPipelineLayout(creDevice.device(), simpleRenderSystem->getoutpipelineLayout(), nullptr);
    }

    void CreatorEngine::RenderScreen::initrun() {

        camera.setPerspectiveProjection(glm::radians(50.f), creRenderer.getAspectRatio(), 0.1f, 100.f);

        globalUbo.projection = camera.getProjection();
        globalUbo.view = camera.getView();
        globalUbo.inverseView = camera.getInverseView();
        globalUbo.screenSize[0] = 5000.;
        globalUbo.screenSize[1] = 5000.;

        uboBuffers.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);
        qDebug() << sizeof(GlobalUbo) << "  hi there........ \n";
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(creDevice.physical_Device(), &props);
        qDebug() << props.limits.maxComputeSharedMemorySize << " memory....." << "\n";
        qDebug() << props.limits.maxComputeWorkGroupInvocations << "\n";
        qDebug() << props.limits.maxComputeWorkGroupCount[0] << " , " << props.limits.maxComputeWorkGroupCount[1] << " , " << props.limits.maxComputeWorkGroupCount[2] << "\n";
        qDebug() << props.limits.maxComputeWorkGroupSize[0] << " , " << props.limits.maxComputeWorkGroupSize[1] << " , " << props.limits.maxComputeWorkGroupSize[2] << "\n";

        //auto stklm2 = CreImage::createImageFromFile(creDevice, "", 0, 0, false, false, false, true);

        for (int i = 0; i < uboBuffers.size(); i++) {
            uboBuffers[i] = std::make_unique<CreBuffer>(
                creDevice,
                sizeof(GlobalUbo),
                1,
                VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 1, false);
            uboBuffers[i]->map();
            uboBuffers[i]->writeToBuffer(&globalUbo);
            uboBuffers[i]->flush();
        }

        demBuffers.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);

        ssboBuffers.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);
        /*for (int i = 0; i < demBuffers.size(); i++) {
            demBuffers[i] = std::make_unique<CreBuffer>(
                creDevice,
                4000000000,
                1,
                VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
            demBuffers[i]->map();
            demBuffers[i]->writeToBuffer(&globalUbo);
            demBuffers[i]->flush();
        }
        */
        for (int i = 0; i < ssboBuffers.size(); i++) {
            ssboBuffers[i] = std::make_unique<CreBuffer>(
                creDevice,
                sizeof(PixelSsbo),
                1,
                VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 1, false);
            ssboBuffers[i]->map();
            ssboBuffers[i]->writeToBuffer(&pxlssbo);
            //ssboBuffers[1]->flush();
        }
        
        auto const rec = QApplication::primaryScreen()->availableGeometry();// desktop()->screenGeometry();
        qDebug() << rec.width() << " , " << rec.height() << "\n";
        outlineTexture = CreImage::createImageFromFile(creDevice, "", rec.width(), rec.height(), false, true, false, false);


        compSetLayout = CreDescriptorSetLayout::Builder(creDevice)
            .addBinding(0, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, VK_SHADER_STAGE_COMPUTE_BIT)
            .build();

        outlineSetLayout = CreDescriptorSetLayout::Builder(creDevice)
            .addBinding(0, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, VK_SHADER_STAGE_FRAGMENT_BIT)
            .build();

        globalSetLayout = CreDescriptorSetLayout::Builder(creDevice)
            .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
            .addBinding(1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
            .addBinding(2, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, VK_SHADER_STAGE_COMPUTE_BIT)
            .build();

        objectSetLayout = CreDescriptorSetLayout::Builder(creDevice)
            .addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS)
            .addBinding(1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
            .build();

        compDescriptorSets.resize(1);
        globalDescriptorSets.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);
        outlineDescriptorSets.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);

        //CreDescriptorWriter(*globalSetLayout, *compPool).writeBuffer(0, &bufferInfo1).writeBuffer(1, &bufferInfo2).writeImage(2, &bufferInfo3)
        //    .build(globalDescriptorSets[i]);

        for (int i = 0; i < globalDescriptorSets.size(); i++) {
            // uniform buffers
            auto bufferInfo1 = uboBuffers[i]->descriptorInfo();
            auto bufferInfo2 = ssboBuffers[i]->descriptorInfo();
            auto bufferInfo3 = outlineTexture->descriptorInfo(VK_IMAGE_LAYOUT_GENERAL);

            CreDescriptorWriter(*globalSetLayout, *globalPool).writeBuffer(0, &bufferInfo1).writeBuffer(1, &bufferInfo2).writeImage(2, &bufferInfo3)
                .build(globalDescriptorSets[i]);
            CreDescriptorWriter(*outlineSetLayout, *outlinePool).writeImage(0, &bufferInfo3).build(outlineDescriptorSets[i]);
        }

        simpleRenderSystem->init(
            creDevice,
            creRenderer.getSwapChainRenderPass(),
            outlineSetLayout->getDescriptorSetLayout(),
            globalSetLayout->getDescriptorSetLayout(),
            objectSetLayout->getDescriptorSetLayout()
        );

        pointLightSystem->init(
            creDevice,
            creRenderer.getSwapChainRenderPass(),
            globalSetLayout->getDescriptorSetLayout()
        );

        camRot_callBack(0., 0.);
    }

    void CreatorEngine::RenderScreen::run() {
        
        if (QWidget::isVisible()) {
            auto newTime = std::chrono::high_resolution_clock::now();

            frameTime = std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
            currentTime = newTime;
            qDebug() << frameTime << " have passed...." << "\n";
            if (auto commandBuffer = creRenderer.beginFrame(width(), height())) {

                frameIndex = creRenderer.getFrameIndex();
                FrameInfo frameInfo{
                    frameIndex,
                    frameTime,
                    commandBuffer,
                    camera,
                    globalDescriptorSets[frameIndex],
                    gCoordinator };

                prepare_for_compute(commandBuffer);
                auto const rec = QApplication::primaryScreen()->availableGeometry();
                simpleRenderSystem->dispathCompute(commandBuffer, globalDescriptorSets[frameIndex], rec.width(), rec.height());
                    //creRenderer.getExtentWidth(), creRenderer.getExtentHeight());
                prepare_for_render(commandBuffer);

                pointLightSystem->update(frameInfo, globalUbo);
                globalUbo.screenSize[0] = (float)creRenderer.getExtentWidth();
                globalUbo.screenSize[1] = (float)creRenderer.getExtentHeight();
                
                uboBuffers[frameIndex]->writeToBuffer(&globalUbo);
                uboBuffers[frameIndex]->flush();
                
                // render
                creRenderer.beginSwapChainRenderPass(commandBuffer);

                // order here matters
                if (rend == 0) {
                    simpleRenderSystem->renderGameObjects(frameInfo, outlineTexture->getTeximage());
                    //simpleRenderSystem->renderOutline(frameInfo);
                }
                else if (rend == 1) {
                    //simpleRenderSystem->renderGameObjects(frameInfo, 0, rotatv, transv, scalev);
                    simpleRenderSystem->renderOutline(commandBuffer, outlineDescriptorSets[frameIndex]);
                    transv = glm::vec3{ 0.f };
                    scalev = glm::vec3{ 0.f };
                    rotatv = glm::vec3{ 0.f };
                }
                else if (rend == 2) {
                    simpleRenderSystem->renderGameObjects(frameInfo, 1, rotatv, transv, scalev);
                    //simpleRenderSystem->renderOutline(frameInfo);
                    rend = 0;
                }
                else if (rend == 3) {
                    simpleRenderSystem->renderGameObjects(frameInfo, 2, rotatv, transv, scalev);
                }
                pointLightSystem->render(frameInfo);
                creRenderer.endSwapChainRenderPass(commandBuffer);
                //creRenderer.beginSwapChainRenderPass(commandBuffer, false);
                
                //simpleRenderSystem->renderOutline(frameInfo);
                
                //creRenderer.endSwapChainRenderPass(commandBuffer);

                creRenderer.endFrame(width(), height());
            }
        }
    }

    void CreatorEngine::RenderScreen::pauseRun() {
        vkDeviceWaitIdle(creDevice.device());
    }

    void CreatorEngine::RenderScreen::prepare_for_compute(VkCommandBuffer commandBuffer) {
        VkImageMemoryBarrier imageMemoryBarrier = {};
        imageMemoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        // We won't be changing the layout of the image
        imageMemoryBarrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageMemoryBarrier.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        imageMemoryBarrier.image = outlineTexture->getTeximage();
        imageMemoryBarrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
        imageMemoryBarrier.srcAccessMask = VK_ACCESS_NONE_KHR;
        imageMemoryBarrier.dstAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
        imageMemoryBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        imageMemoryBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        vkCmdPipelineBarrier(
            commandBuffer,
            VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
            VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
            0,
            0, nullptr,
            0, nullptr,
            1, &imageMemoryBarrier);

    }

    void CreatorEngine::RenderScreen::prepare_for_render(VkCommandBuffer commandBuffer) {
        VkImageMemoryBarrier imageMemoryBarrier = {};
        imageMemoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        // We won't be changing the layout of the image
        imageMemoryBarrier.oldLayout = VK_IMAGE_LAYOUT_GENERAL;
        imageMemoryBarrier.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        imageMemoryBarrier.image = outlineTexture->getTeximage();
        imageMemoryBarrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
        imageMemoryBarrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
        imageMemoryBarrier.dstAccessMask = VK_ACCESS_NONE_KHR;
        imageMemoryBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        imageMemoryBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        vkCmdPipelineBarrier(
            commandBuffer,
            VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
            VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
            0,
            0, nullptr,
            0, nullptr,
            1, &imageMemoryBarrier);

    }

    std::string CreatorEngine::RenderScreen::loadGameObject(QTreeWidgetItem* idx, std::string adrs) {

        components::entity_buffer enttbuff;
        bool val = enttbuff.loadModel(creDevice, adrs);
        if (!val) return "None";
        enttbuff.texture = CreImage::createImageFromFile(creDevice, "D:/MyProjects/CreEngine/CommonResources/Textures/wood.jpeg", 0, 0);

        unsigned int entity = gCoordinator.CreateEntity();

        components::Transform transform;
        components::ObjectUniformData objUbo;

        std::string id = std::to_string(entity);
        unsigned int entt = entity;
        glm::vec4 ids{ 0.f };
        int num = 3;

        while (entt > 0) {
            float rem = entt % 1000;
            ids[num] = rem;
            entt /= 1000;
            num -= 1;
        }
        
        objUbo.modelMatrix = transform.mat4();
        objUbo.normalMatrix = transform.normalMatrix();
        objUbo.objid = ids;
        objUbo.selection[3] = 1.f;
        std::cout << std::to_string(ids[3]) << "\n";
        components::TreeID oid;
        oid.idx = idx;
        
        enttbuff.pool = CreDescriptorPool::Builder(creDevice)
            .setMaxSets(CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .addPoolSize(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, CreSwapChain::MAX_FRAMES_IN_FLIGHT)
            .build();

        enttbuff.uboBuffers.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);

        for (int i = 0; i < enttbuff.uboBuffers.size(); i++) {
            enttbuff.uboBuffers[i] = std::make_unique<CreBuffer>(
                creDevice,
                sizeof(components::ObjectUniformData),
                1,
                VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
            enttbuff.uboBuffers[i]->map();
            enttbuff.uboBuffers[i]->writeToBuffer(&objUbo);
            enttbuff.uboBuffers[i]->flush();
        }

        enttbuff.objectDescriptorSets.resize(CreSwapChain::MAX_FRAMES_IN_FLIGHT);
        
        for (int i = 0; i < enttbuff.objectDescriptorSets.size(); i++) {
            // uniform buffers
            auto bufferInfo1 = enttbuff.uboBuffers[i]->descriptorInfo();
            auto bufferInfo2 = enttbuff.texture->descriptorInfo();
            CreDescriptorWriter(*objectSetLayout, *enttbuff.pool).writeBuffer(0, &bufferInfo1).writeImage(1, &bufferInfo2)
                .build(enttbuff.objectDescriptorSets[i]);

        }
        
        gCoordinator.AddComponent(entity, oid);
        gCoordinator.AddComponent(entity, transform);
        gCoordinator.AddComponent(entity, enttbuff);
        gCoordinator.AddComponent(entity, objUbo);
        
        selectedItems.clear();
        rend = 2;
        run();

        Parent->sceneitems.clearSelection();

        selectedItems.insert(id);
        rend = 1;

        modelSize += 1;

        return id;
    }

    void CreatorEngine::RenderScreen::createLight() {
        std::vector<glm::vec3> lightColors{
            {1.f, .1f, .1f},
            {.1f, .1f, 1.f},
            {.1f, 1.f, .1f},
            {1.f, 1.f, .1f},
            {.1f, 1.f, 1.f},
            {1.f, 1.f, 1.f}  //
        };

        for (int i = 0; i < lightColors.size(); i++) {

            if (MAX_LIGHTS != lightSize) {
                lightSize += 1;
                globalUbo.numLights += 1;
            }
            else { return; }

            unsigned int entity = gCoordinator.CreateEntity();

            components::Light lightbuf;
            lightbuf.lightIntensity = 0.2f;
            lightbuf.color = lightColors[i];

            components::Transform transform;
            //auto pointLight = CreGameLights::makePointLight(0.2f);
            //pointLight.color = lightColors[i];
            auto rotateLight = glm::rotate(
                glm::mat4(1.f),
                (i * glm::two_pi<float>()) / lightColors.size(),
                { 0.f, -1.f, 0.f });

            transform.position = glm::vec3(rotateLight * glm::vec4(-1.f, -1.f, -1.f, 1.f));
            transform.scale = glm::vec3{ 0.1f };

            gCoordinator.AddComponent(entity, lightbuf);
            gCoordinator.AddComponent(entity, transform);
        }
    }

    void CreatorEngine::RenderScreen::camRot_callBack(float xoffset, float yoffset) {

        float sensitivity = 0.2f;
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        camera.yaw += xoffset;
        camera.pitch += yoffset;

        if (camera.pitch > 45.0f)
            camera.pitch = 45.0f;
        if (camera.pitch < -45.0f)
            camera.pitch = -45.0f;

        glm::vec3 target{};
        target.x = cos(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
        target.y = sin(glm::radians(camera.pitch));
        target.z = sin(glm::radians(camera.yaw)) * cos(glm::radians(camera.pitch));
        camera.setViewTarget(camera.camPos, glm::normalize(target), camera.camUp);

        globalUbo.view = camera.getView();
        globalUbo.inverseView = camera.getInverseView();

    }

    void CreatorEngine::RenderScreen::objMov_callBack(float xoffset, float yoffset) {

        float sensitivity = 0.002f;
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        glm::vec3 lTOr = glm::normalize(glm::vec3{ camera.getView()[0][0], camera.getView()[1][0], camera.getView()[2][0] });
        glm::vec3 uTOd = glm::normalize(glm::vec3{ camera.getView()[0][1], camera.getView()[1][1], camera.getView()[2][1] });

        rend = 1;

        transv = glm::vec3{ xoffset } *lTOr + glm::vec3{ yoffset } *uTOd;

    }

    void CreatorEngine::RenderScreen::objRot_callBack(float xoffset, float yoffset) {

        float sensitivity = 0.002f;
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        glm::vec3 lTOr = glm::normalize(glm::vec3{ camera.getView()[0][0], camera.getView()[1][0], camera.getView()[2][0] });
        glm::vec3 uTOd = glm::normalize(glm::vec3{ camera.getView()[0][1], camera.getView()[1][1], camera.getView()[2][1] });

        rend = 1;

        rotatv = glm::vec3{ xoffset } *lTOr + glm::vec3{ yoffset } *uTOd;

    }

    void CreatorEngine::RenderScreen::objScl_callBack(float xoffset, float yoffset) {

        float sensitivity = 0.02f;
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        rend = 1;

        scalev = glm::vec3{ xoffset / 2 + yoffset / 2 };
    }

    void CreatorEngine::RenderScreen::deleteModel(std::string data) {

        //vkDeviceWaitIdle(creDevice.device());

        QTreeWidgetItem* item = gCoordinator.GetComponent<components::TreeID>(std::stoi(data)).idx;
        gCoordinator.DestroyEntity(std::stoi(data));//gameModels.erase(std::stoi(data));
        data = "M" + data;

        auto a = remove(Parent->OIDS.begin(), Parent->OIDS.end(), data);
        if (item->parent() == nullptr) Parent->sceneitems.invisibleRootItem()->removeChild(item);
        else item->parent()->removeChild(item);
    }

    void CreatorEngine::RenderScreen::deleteLight(std::string data) {}

    void CreatorEngine::RenderScreen::deleteCollection(QTreeWidgetItem* item) {

        while (item->childCount() > 0) {
            std::string data = item->child(0)->data(0, 11).toString().toStdString();
            if (data == "Collection") { deleteCollection(item->child(0)); }
            else if (data.at(0) == *"M") deleteModel(data.erase(0, 1));
            else deleteLight(data.erase(0, 1));
        }
        if (item->parent() == nullptr) Parent->sceneitems.invisibleRootItem()->removeChild(item);
        else item->parent()->removeChild(item);
    }

    void CreatorEngine::RenderScreen::selectItem(std::string data) {
        
        if (!gCoordinator.GetComponent<components::TreeID>(std::stoi(data)).Selected) {
            gCoordinator.GetComponent<components::TreeID>(std::stoi(data)).Selected = true;

            gCoordinator.GetComponent<components::ObjectUniformData>(std::stoi(data)).selection[3] = 1.f;
            gCoordinator.GetComponent<components::entity_buffer>(std::stoi(data)).uboBuffers[0]->writeToBuffer(&gCoordinator.GetComponent<components::ObjectUniformData>(std::stoi(data)));
            gCoordinator.GetComponent<components::entity_buffer>(std::stoi(data)).uboBuffers[1]->writeToBuffer(&gCoordinator.GetComponent<components::ObjectUniformData>(std::stoi(data)));
            gCoordinator.GetComponent<components::entity_buffer>(std::stoi(data)).uboBuffers[2]->writeToBuffer(&gCoordinator.GetComponent<components::ObjectUniformData>(std::stoi(data)));
            selectedItems.insert(data);
        }
    };

    void CreatorEngine::RenderScreen::getPix(int cselect) {

        ssboBuffers[0]->writeToObject(&pxlssbo);

        pxlssbo.pix = { 0, 0 };
        
        if (pxlssbo.cord[1] == 0.5) {
            rend = 2;
            run();
            selectedItems.clear();
            Parent->sceneitems.clearSelection();

            return;
        }

        unsigned int entity = (unsigned int)pxlssbo.depth[1] * 100000000 + (unsigned int)pxlssbo.cord[0] * 10000 + (unsigned int)pxlssbo.cord[1];

        if (cselect == 0) {
            selectedItems.clear();
            rend = 2;
            run();
            Parent->sceneitems.clearSelection();
        }

        gCoordinator.GetComponent<components::TreeID>(entity).idx->setSelected(true);

        //Parent->currentItem = &gameModels.at(oid);
        selectItem(std::to_string(entity));

        QModelIndex index = Parent->sceneitems.indexFromItem(gCoordinator.GetComponent<components::TreeID>(entity).idx);

        for (QModelIndex parIdx = index.parent(); parIdx.isValid(); parIdx = parIdx.parent()) {
            Parent->sceneitems.update(parIdx);
        }

        Parent->on_select = std::to_string(entity);

        pxlssbo.depth = { 0.f, 0.5 };
        pxlssbo.cord = { 0.5, 0.5 };
        ssboBuffers[0]->writeToBuffer(&pxlssbo);
        ssboBuffers[1]->writeToBuffer(&pxlssbo);
        ssboBuffers[2]->writeToBuffer(&pxlssbo);

    }

    void CreatorEngine::RenderScreen::mousePressEvent(QMouseEvent* event) {

        prevx = 0.f;
        prevy = 0.f;
        this->unsetCursor();

        if (!(grab || scale || rotate || c_move)) {
            pxlssbo.pix = { event->x(), event->y() };

            ssboBuffers[0]->writeToBuffer(&pxlssbo);
            ssboBuffers[1]->writeToBuffer(&pxlssbo);
            ssboBuffers[2]->writeToBuffer(&pxlssbo);
            run();

        }
    }

    void CreatorEngine::RenderScreen::mouseMoveEvent(QMouseEvent* event) {
        if (c_move) {
            float xoffset = -(prevx - this->cursor().pos().x());
            float yoffset = prevy - this->cursor().pos().y();

            this->cursor().setPos(prevx, prevy);

            camRot_callBack(xoffset, yoffset);
            run();
        }
        else if (grab) {
            float xoffset = -(prevx - this->cursor().pos().x());
            float yoffset = -(prevy - this->cursor().pos().y());

            this->cursor().setPos(prevx, prevy);

            objMov_callBack(xoffset, yoffset);
            run();
        }
        else if (scale) {
            float xoffset = -(prevx - this->cursor().pos().x());
            float yoffset = -(prevy - this->cursor().pos().y());

            this->cursor().setPos(prevx, prevy);

            objScl_callBack(xoffset, yoffset);
            run();
        }
        else if (rotate) {
            float xoffset = prevx - this->cursor().pos().x();
            float yoffset = -(prevy - this->cursor().pos().y());

            this->cursor().setPos(prevx, prevy);

            objRot_callBack(yoffset, xoffset);
            run();
        }
    }

    void CreatorEngine::RenderScreen::mouseReleaseEvent(QMouseEvent* event) {

        if (!(grab || scale || rotate || c_move)) {
            if (event->modifiers() == Qt::ShiftModifier) { getPix(1); }
            else { getPix(0); }
        }
        else {
            allAxis = true; c_move = false; grab = false; scale = false; rotate = false; xAxis = false;
            yAxis = false; zAxis = false;
        }
    }

    void CreatorEngine::RenderScreen::keyPressEvent(QKeyEvent* event) {
        if (event->modifiers() == Qt::ShiftModifier and event->key() == Qt::Key_A) { std::cout << "Shift + A" << std::endl; }
        else if (event->key() == Qt::Key_P) { std::cout << "printing" << std::endl; }
        //#######################################
        //###### camera controls activation #####
        else if (event->key() == Qt::Key_C) {
            c_move = true; grab = false; scale = false; rotate = false;
            this->setCursor(Qt::BlankCursor);

            auto cpos = this->mapToGlobal(QPoint(pos().x(), pos().y()));
            float mx = int(cpos.x() + this->width() / 2.f);
            float my = int(cpos.y() + this->height() / 2.f);
            this->cursor().setPos(mx, my);

            prevx = this->cursor().pos().x();
            prevy = this->cursor().pos().y();
        }
        //#######################################
        //########### camera controls ###########
        else if (event->key() == Qt::Key_Up) {
            camera.camPos += camera.camDir * 30.0f * frameTime;
            camera.setViewTarget(camera.camPos, camera.camDir, camera.camUp);
            globalUbo.view = camera.getView();
            globalUbo.inverseView = camera.getInverseView();
            run();
        }
        else if (event->key() == Qt::Key_Down) {
            camera.camPos -= camera.camDir * 30.0f * frameTime;
            camera.setViewTarget(camera.camPos, camera.camDir, camera.camUp);
            globalUbo.view = camera.getView();
            globalUbo.inverseView = camera.getInverseView();
            run();
        }
        else if (event->key() == Qt::Key_Right) {
            camera.camPos += glm::normalize(glm::cross(camera.camDir, camera.camUp)) * 30.0f * frameTime;
            camera.setViewTarget(camera.camPos, camera.camDir, camera.camUp);
            globalUbo.view = camera.getView();
            globalUbo.inverseView = camera.getInverseView();
            run();
        }
        else if (event->key() == Qt::Key_Left) {
            camera.camPos -= glm::normalize(glm::cross(camera.camDir, camera.camUp)) * 30.0f * frameTime;
            camera.setViewTarget(camera.camPos, camera.camDir, camera.camUp);
            globalUbo.view = camera.getView();
            globalUbo.inverseView = camera.getInverseView();
            run();
        }
        //#######################################
        //###### moving models and lights #######
        else if (event->key() == Qt::Key_G && selectedItems.size() > 0) {
            c_move = false; grab = true; scale = false; rotate = false;
            this->setCursor(Qt::BlankCursor);

            auto cpos = this->mapToGlobal(QPoint(pos().x(), pos().y()));
            float mx = int(cpos.x() + this->width() / 2.f);
            float my = int(cpos.y() + this->height() / 2.f);
            this->cursor().setPos(mx, my);

            prevx = this->cursor().pos().x();
            prevy = this->cursor().pos().y();
            std::cout << "Grabbing...." << std::endl;
        }
        else if (event->key() == Qt::Key_S && selectedItems.size() > 0) {
            c_move = false; grab = false; scale = true; rotate = false;
            this->setCursor(Qt::BlankCursor);

            auto cpos = this->mapToGlobal(QPoint(pos().x(), pos().y()));
            float mx = int(cpos.x() + this->width() / 2.f);
            float my = int(cpos.y() + this->height() / 2.f);
            this->cursor().setPos(mx, my);

            prevx = this->cursor().pos().x();
            prevy = this->cursor().pos().y();
            std::cout << "Scalling...." << std::endl;
        }
        else if (event->key() == Qt::Key_R && selectedItems.size() > 0) {
            c_move = false; grab = false; scale = false; rotate = true;
            this->setCursor(Qt::BlankCursor);

            auto cpos = this->mapToGlobal(QPoint(pos().x(), pos().y()));
            float mx = int(cpos.x() + this->width() / 2.f);
            float my = int(cpos.y() + this->height() / 2.f);
            this->cursor().setPos(mx, my);

            prevx = this->cursor().pos().x();
            prevy = this->cursor().pos().y();
            std::cout << "Rotating...." << std::endl;
        }
        //#######################################
        //#### changing x, y, z or all axis #####
        else if (event->key() == Qt::Key_X) {
            xAxis = true; yAxis = false; zAxis = false; allAxis = false;
            std::cout << "X-Axis...." << std::endl;
        }
        else if (event->key() == Qt::Key_Y) {
            xAxis = false; yAxis = true; zAxis = false; allAxis = false;
            std::cout << "Y-Axis...." << std::endl;
        }
        else if (event->key() == Qt::Key_Z) {
            xAxis = false; yAxis = false; zAxis = true; allAxis = false;
            std::cout << "Z-Axis...." << std::endl;
        }
        //#######################################
        else if (event->key() == Qt::Key_A) {
            if (event->modifiers() == Qt::ControlModifier) {
                //selectedItems = set(self.models3d.keys());
                std::cout << "Selecting all...." << std::endl;
            }
            else if (grab || scale || rotate) {
                xAxis = false; yAxis = false; zAxis = false; allAxis = true;
                std::cout << "All-Axis...." << std::endl;
            }
        }
        else if (event->key() == Qt::Key_I && event->modifiers() != Qt::ShiftModifier) {
            //and event.modifiers() != Qt.CtrlModifier:
            std::cout << "Killing" << std::endl;
        }
        else if (event->key() == Qt::Key_Delete) {
            pauseRun();
            for (QTreeWidgetItem* i : Parent->sceneitems.selectedItems()) {
                std::string data = i->data(0, 11).toString().toStdString();
                if (data == "Collection") { deleteCollection(i); }
                else if (data.at(0) == *"M") deleteModel(data.erase(0, 1));
                else deleteLight(data.erase(0, 1));
            }
        }
        else if (event->key() == Qt::Key_H) {
            for (std::string i : selectedItems) {
                if (gCoordinator.GetComponent<components::TreeID>(std::stoi(i)).Hidden) {
                    gCoordinator.GetComponent<components::TreeID>(std::stoi(i)).Hidden = false;
                }
                else { gCoordinator.GetComponent<components::TreeID>(std::stoi(i)).Hidden = true; }
            }
        }
    }

    void CreatorEngine::RenderScreen::resizeEvent(QResizeEvent* event) {

        if (event->size() != event->oldSize()) {
            run();
            QWidget::resizeEvent(event);
            camera.setPerspectiveProjection(glm::radians(50.f), creRenderer.getAspectRatio(), 0.1f, 100.f);
            globalUbo.projection = camera.getProjection();
        }

    }

}