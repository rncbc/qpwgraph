// qpwgraph_layout.h
//
/****************************************************************************
   Copyright (C) 2026, ArturoAtomplay. All rights reserved.

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License
   as published by the Free Software Foundation; either version 2
   of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License along
   with this program; if not, write to the Free Software Foundation, Inc.,
   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

*****************************************************************************/

#ifndef __qpwgraph_layout_h
#define __qpwgraph_layout_h

#include <QList>
#include <QHash>
#include <QPointF>
#include <QSizeF>
#include <QVector>


class qpwgraph_node;


//----------------------------------------------------------------------------
// qpwgraph_layout -- Layered (Sugiyama style) automatic graph layout.
//
// Flows left to right: sources on the left, sinks on the right. Each
// connected component is laid out on its own; unconnected nodes are
// set aside in a band below. A device and its "[Monitor]" node are
// kept side by side. Long connections get placeholder slots so they
// don't run across other nodes; ordering minimizes crossings
// at the port level and nodes are aligned so wires run as straight
// as possible, without overlapping.
//
// Returns the new node positions; nothing is changed on the nodes.

class qpwgraph_layout
{
public:

	qpwgraph_layout(const QList<qpwgraph_node *>& nodes);

	QHash<qpwgraph_node *, QPointF> arrange();

private:

	// A (possibly placeholder) node in the layered graph.
	struct Vertex
	{
		qpwgraph_node *node; // nullptr for placeholders.
		qreal w, h;
		int layer;
		qreal y;
	};

	// A connection between vertices on adjacent layers.
	struct Segment
	{
		int u, v;     // u on layer L, v on layer L+1.
		qreal uy, vy; // port offsets from each vertex top.
	};

	// A connection between two of the original nodes, or a tie
	// between a device and its monitor.
	struct Edge
	{
		int u, v;     // u output node, v input node.
		qreal uy, vy; // port offsets from each node top.
		bool tie;     // not an actual connection.
	};

	// Lays out one connected component, anchored at (0,0);
	// returns its size.
	QSizeF layoutComponent(const QList<int>& nodes,
		const QList<Edge>& edges, QHash<int, QPointF>& positions);

	// Ordering and alignment helpers.
	void packLayer(const QList<int>& layer);
	void sortLayer(QList<int>& layer, bool down,
		const QVector<QList<int> >& segs_in,
		const QVector<QList<int> >& segs_out);
	void alignLayer(const QList<int>& layer, bool down, bool up,
		const QVector<QList<int> >& segs_in,
		const QVector<QList<int> >& segs_out);
	void placeLayer(const QList<int>& layer, bool down,
		const QVector<QList<int> >& segs_in,
		const QVector<QList<int> >& segs_out);
	int countCrossings(const QVector<QList<int> >& layers,
		const QVector<QList<int> >& segs_out) const;
	qreal gap(int v1, int v2) const;

	QList<qpwgraph_node *> m_nodes;

	QVector<Vertex>  m_vertices;
	QVector<Segment> m_segments;
};


#endif	// __qpwgraph_layout_h

// end of qpwgraph_layout.h
