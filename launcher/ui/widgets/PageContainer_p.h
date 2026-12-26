/* Copyright 2013-2021 MultiMC Contributors
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <QEvent>
#include <QFontMetrics>
#include <QIcon>
#include <QListView>
#include <QPainter>
#include <QScrollBar>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>

class BasePage;
const int pageIconSize = 24;

namespace AeroMC {
inline QColor blendPageColors(const QColor& from, const QColor& to, qreal amount)
{
    amount = qBound<qreal>(0.0, amount, 1.0);
    return QColor::fromRgbF(from.redF() + (to.redF() - from.redF()) * amount,
                            from.greenF() + (to.greenF() - from.greenF()) * amount,
                            from.blueF() + (to.blueF() - from.blueF()) * amount,
                            from.alphaF() + (to.alphaF() - from.alphaF()) * amount);
}
}  // namespace AeroMC

class PageViewDelegate : public QStyledItemDelegate {
   public:
    explicit PageViewDelegate(QObject* parent) : QStyledItemDelegate(parent) {}
    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        QSize size = QStyledItemDelegate::sizeHint(option, index);
        size.setHeight(qMax(size.height(), 40));
        return size;
    }

    // AeroMC: rounded Breeze-style section card with a soft highlight and a left accent stripe when selected
    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const bool enabled = option.state & QStyle::State_Enabled;
        const bool selected = option.state & QStyle::State_Selected;
        const bool hovered = option.state & QStyle::State_MouseOver;

        const QPalette& palette = option.palette;
        const QColor accent = palette.color(QPalette::Highlight);
        const QColor card = palette.color(QPalette::Button);
        QColor textColor = palette.color(enabled ? QPalette::Normal : QPalette::Disabled, QPalette::Text);

        const QRectF cardRect = QRectF(option.rect).adjusted(2.0, 2.0, -2.0, -2.0);
        const QRectF iconRect(cardRect.left() + 14.0, cardRect.center().y() - 10.0, 20.0, 20.0);
        const QRectF textRect(iconRect.right() + 8.0, cardRect.top(), qMax(0.0, cardRect.right() - iconRect.right() - 16.0),
                              cardRect.height());

        painter->setPen(Qt::NoPen);
        if (selected) {
            painter->setBrush(AeroMC::blendPageColors(card, accent, 0.14));
            painter->drawRoundedRect(cardRect, 8.0, 8.0);

            QColor outline = AeroMC::blendPageColors(card, accent, 0.35);
            outline.setAlphaF(0.75);
            painter->setPen(QPen(outline, 1.0));
            painter->setBrush(Qt::NoBrush);
            painter->drawRoundedRect(cardRect.adjusted(0.5, 0.5, -0.5, -0.5), 8.0, 8.0);

            painter->setPen(Qt::NoPen);
            painter->setBrush(accent);
            const QRectF stripeRect(cardRect.left() + 4.0, cardRect.top() + 7.0, 3.0, qMax(0.0, cardRect.height() - 14.0));
            painter->drawRoundedRect(stripeRect, 1.5, 1.5);
        } else if (hovered && enabled) {
            painter->setBrush(AeroMC::blendPageColors(card, accent, 0.07));
            painter->drawRoundedRect(cardRect, 8.0, 8.0);
        }

        const QIcon icon = index.data(Qt::DecorationRole).value<QIcon>();
        if (!icon.isNull()) {
            icon.paint(painter, iconRect.toRect(), Qt::AlignCenter, enabled ? QIcon::Normal : QIcon::Disabled, QIcon::Off);
        }

        QFont font = option.font;
        font.setBold(selected);
        painter->setFont(font);
        if (selected) {
            textColor = AeroMC::blendPageColors(textColor, accent, 0.25);
        }
        painter->setPen(textColor);

        const QString text = index.data(Qt::DisplayRole).toString();
        const QFontMetrics metrics(font);
        const QString elided = metrics.elidedText(text, Qt::ElideRight, static_cast<int>(textRect.width()));
        painter->drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, elided);

        painter->restore();
    }
};

class PageModel : public QAbstractListModel {
   public:
    PageModel(QObject* parent = 0) : QAbstractListModel(parent)
    {
        QPixmap empty(pageIconSize, pageIconSize);
        empty.fill(Qt::transparent);
        m_emptyIcon = QIcon(empty);
    }
    virtual ~PageModel() {}

    int rowCount(const QModelIndex& parent = QModelIndex()) const { return parent.isValid() ? 0 : m_pages.size(); }
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const
    {
        switch (role) {
            case Qt::DisplayRole:
                return m_pages.at(index.row())->displayName();
            case Qt::DecorationRole: {
                QIcon icon = m_pages.at(index.row())->icon();
                if (icon.isNull())
                    icon = m_emptyIcon;
                // HACK: fixes icon stretching on windows. TODO: report Qt bug for this
                return QIcon(icon.pixmap(QSize(48, 48)));
            }
        }
        return QVariant();
    }

    void setPages(const QList<BasePage*>& pages)
    {
        beginResetModel();
        m_pages = pages;
        endResetModel();
    }
    const QList<BasePage*>& pages() const { return m_pages; }

    BasePage* findPageEntryById(QString id)
    {
        for (auto page : m_pages) {
            if (page->id() == id)
                return page;
        }
        return nullptr;
    }

    QList<BasePage*> m_pages;
    QIcon m_emptyIcon;
};

class PageView : public QListView {
   public:
    PageView(QWidget* parent = 0) : QListView(parent)
    {
        setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Expanding);
        setItemDelegate(new PageViewDelegate(this));
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setMouseTracking(true);
        viewport()->setAttribute(Qt::WA_Hover, true);
    }

    virtual QSize sizeHint() const
    {
        int width = sizeHintForColumn(0) + frameWidth() * 2 + 5;
        if (verticalScrollBar()->isVisible())
            width += verticalScrollBar()->width();
        return QSize(width, 100);
    }

    virtual bool eventFilter(QObject* obj, QEvent* event)
    {
        if (obj == verticalScrollBar() && (event->type() == QEvent::Show || event->type() == QEvent::Hide))
            updateGeometry();
        return QListView::eventFilter(obj, event);
    }
};
