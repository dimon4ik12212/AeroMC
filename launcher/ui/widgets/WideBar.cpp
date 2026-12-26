#include "WideBar.h"

#include <QContextMenuEvent>
#include <QCryptographicHash>
#include <QEasingCurve>
#include <QEnterEvent>
#include <QPainter>
#include <QPropertyAnimation>
#include <QToolButton>

#include <algorithm>

namespace {
QColor mixColors(const QColor& from, const QColor& to, qreal amount)
{
    amount = qBound<qreal>(0.0, amount, 1.0);
    return QColor::fromRgbF(from.redF() + (to.redF() - from.redF()) * amount,
                            from.greenF() + (to.greenF() - from.greenF()) * amount,
                            from.blueF() + (to.blueF() - from.blueF()) * amount,
                            from.alphaF() + (to.alphaF() - from.alphaF()) * amount);
}

void animateButtonProgress(QPropertyAnimation* animation, qreal current, qreal target)
{
    if (animation == nullptr) {
        return;
    }
    animation->stop();
    if (qFuzzyCompare(current + 1.0, target + 1.0)) {
        return;
    }
    animation->setStartValue(current);
    animation->setEndValue(target);
    animation->start();
}
}  // namespace

// AeroMC: sidebar action button with animated rounded hover/checked highlight
class ActionButton : public QToolButton {
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
    Q_PROPERTY(qreal checkProgress READ checkProgress WRITE setCheckProgress)
   public:
    ActionButton(QAction* action, QWidget* parent = nullptr, bool use_default_action = false)
        : QToolButton(parent), m_action(action), m_use_default_action(use_default_action)
    {
        m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
        m_hoverAnimation->setDuration(160);
        m_hoverAnimation->setEasingCurve(QEasingCurve::OutCubic);
        m_checkAnimation = new QPropertyAnimation(this, "checkProgress", this);
        m_checkAnimation->setDuration(200);
        m_checkAnimation->setEasingCurve(QEasingCurve::OutCubic);

        setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        // workaround for breeze and breeze forks
        setProperty("_kde_toolButton_alignment", Qt::AlignLeft);

        if (m_use_default_action) {
            setDefaultAction(action);
        } else {
            connect(this, &ActionButton::clicked, action, &QAction::trigger);
        }
        connect(action, &QAction::changed, this, &ActionButton::actionChanged);

        actionChanged();
    };

    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal value)
    {
        value = qBound<qreal>(0.0, value, 1.0);
        if (qFuzzyCompare(m_hoverProgress + 1.0, value + 1.0)) {
            return;
        }
        m_hoverProgress = value;
        update();
    }

    qreal checkProgress() const { return m_checkProgress; }
    void setCheckProgress(qreal value)
    {
        value = qBound<qreal>(0.0, value, 1.0);
        if (qFuzzyCompare(m_checkProgress + 1.0, value + 1.0)) {
            return;
        }
        m_checkProgress = value;
        update();
    }

   public slots:
    void actionChanged()
    {
        setEnabled(m_action->isEnabled());
        // better pop up mode
        if (m_action->menu()) {
            setPopupMode(QToolButton::MenuButtonPopup);
        }
        if (!m_use_default_action) {
            setMenu(m_action->menu());
            setCheckable(m_action->isCheckable());
            setChecked(m_action->isChecked());
            setText(m_action->text());
            setIcon(m_action->icon());
            setToolTip(m_action->toolTip());
            setHidden(!m_action->isVisible());
        }
        setFocusPolicy(Qt::NoFocus);
    }

   protected:
    void enterEvent(QEnterEvent* event) override
    {
        animateButtonProgress(m_hoverAnimation, m_hoverProgress, 1.0);
        QToolButton::enterEvent(event);
    }

    void leaveEvent(QEvent* event) override
    {
        animateButtonProgress(m_hoverAnimation, m_hoverProgress, 0.0);
        QToolButton::leaveEvent(event);
    }

    void checkStateSet() override
    {
        QToolButton::checkStateSet();
        animateButtonProgress(m_checkAnimation, m_checkProgress, isChecked() ? 1.0 : 0.0);
    }

    void paintEvent(QPaintEvent* event) override
    {
        const qreal hover = m_hoverProgress;
        const qreal checked = m_checkProgress;
        if (isEnabled() && (hover > 0.001 || checked > 0.001)) {
            const QPalette currentPalette = palette();
            QColor base = currentPalette.color(QPalette::Button);
            const QColor accent = currentPalette.color(QPalette::Highlight);
            base.setAlpha(255);

            const qreal fillAmount = 0.16 * hover * (1.0 - checked) + 0.30 * checked;
            const qreal borderAmount = 0.45 * hover * (1.0 - checked) + 0.90 * checked;
            QColor border = mixColors(base, accent, borderAmount);
            border.setAlphaF(qBound<qreal>(0.0, 0.35 * hover * (1.0 - checked) + 0.55 * checked, 1.0));

            QPainter painter(this);
            painter.setRenderHint(QPainter::Antialiasing, true);
            painter.setPen(QPen(border, 1.0));
            painter.setBrush(mixColors(base, accent, fillAmount));
            painter.drawRoundedRect(QRectF(rect()).adjusted(1.5, 1.5, -1.5, -1.5), 8.0, 8.0);
        }
        QToolButton::paintEvent(event);
    }

   private:
    QAction* m_action;
    bool m_use_default_action;
    qreal m_hoverProgress = 0.0;
    qreal m_checkProgress = 0.0;
    QPropertyAnimation* m_hoverAnimation = nullptr;
    QPropertyAnimation* m_checkAnimation = nullptr;
};

WideBar::WideBar(const QString& title, QWidget* parent) : QToolBar(title, parent)
{
    setFloatable(false);
    setMovable(false);
}

WideBar::WideBar(QWidget* parent) : QToolBar(parent)
{
    setFloatable(false);
    setMovable(false);
}

void WideBar::addAction(QAction* action)
{
    BarEntry entry;
    entry.bar_action = addWidget(new ActionButton(action, this, m_use_default_action));
    entry.menu_action = action;
    entry.type = BarEntry::Type::Action;

    m_entries.push_back(entry);
}

void WideBar::addSeparator()
{
    BarEntry entry;
    entry.bar_action = QToolBar::addSeparator();
    entry.type = BarEntry::Type::Separator;

    m_entries.push_back(entry);
}

auto WideBar::getMatching(QAction* act) -> QList<BarEntry>::iterator
{
    auto iter = std::ranges::find_if(m_entries, [act](const BarEntry& entry) { return entry.menu_action == act; });

    return iter;
}

void WideBar::insertActionBefore(QAction* before, QAction* action)
{
    auto iter = getMatching(before);
    if (iter == m_entries.end())
        return;

    BarEntry entry;
    entry.bar_action = insertWidget(iter->bar_action, new ActionButton(action, this, m_use_default_action));
    entry.menu_action = action;
    entry.type = BarEntry::Type::Action;

    m_entries.insert(iter, entry);
}

void WideBar::insertActionAfter(QAction* after, QAction* action)
{
    auto iter = getMatching(after);
    if (iter == m_entries.end())
        return;

    iter++;
    // the action to insert after is present
    // however, the element after it isn't valid
    if (iter == m_entries.end()) {
        // append the action instead of inserting it
        addAction(action);
        return;
    }

    BarEntry entry;
    entry.bar_action = insertWidget(iter->bar_action, new ActionButton(action, this, m_use_default_action));
    entry.menu_action = action;
    entry.type = BarEntry::Type::Action;

    m_entries.insert(iter, entry);
}

QAction* WideBar::insertWidgetBefore(QAction* before, QWidget* widget)
{
    auto iter = getMatching(before);
    if (iter == m_entries.end())
        return nullptr;

    return insertWidget(iter->bar_action, widget);
}

void WideBar::insertSpacer(QAction* action)
{
    auto iter = getMatching(action);
    if (iter == m_entries.end())
        return;

    auto* spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    BarEntry entry;
    entry.bar_action = insertWidget(iter->bar_action, spacer);
    entry.type = BarEntry::Type::Spacer;
    m_entries.insert(iter, entry);
}

QAction* WideBar::insertSeparator(QAction* before)
{
    auto iter = getMatching(before);
    if (iter == m_entries.end())
        return nullptr;

    BarEntry entry;
    entry.bar_action = QToolBar::insertSeparator(iter->bar_action);
    entry.menu_action = entry.bar_action;
    entry.type = BarEntry::Type::Separator;

    m_entries.insert(iter, entry);
    return entry.bar_action;
}

QMenu* WideBar::createContextMenu(QWidget* parent, const QString& title)
{
    auto* contextMenu = new QMenu(title, parent);
    for (auto& item : m_entries) {
        switch (item.type) {
            default:
            case BarEntry::Type::None:
                break;
            case BarEntry::Type::Separator:
            case BarEntry::Type::Spacer:
                contextMenu->addSeparator();
                break;
            case BarEntry::Type::Action:
                contextMenu->addAction(item.menu_action);
                break;
        }
    }
    return contextMenu;
}

void WideBar::removeAction(QAction* action)
{
    auto iter = getMatching(action);
    if (iter == m_entries.end())
        return;

    iter->bar_action->setVisible(false);
    removeAction(iter->bar_action);
    m_entries.erase(iter);
}

#include "WideBar.moc"
