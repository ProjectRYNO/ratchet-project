#ifndef NAVSYSGLOBAL_H
#define NAVSYSGLOBAL_H

#include "vector.h"

typedef unsigned short navg_hnode;
typedef unsigned short navg_hedge;
typedef unsigned short navg_hpath;
typedef unsigned short navg_hcluster;
typedef unsigned short navg_hclusterPath;
typedef unsigned short navg_hsector;

struct navg_edge { // 0x8
	/* 0x0 */ unsigned short type;
	/* 0x2 */ unsigned short flags;
	/* 0x4 */ int infolink;
};

struct navg_path { // 0x8
	/* 0x0 */ navg_hnode nextNode;
	/* 0x2 */ navg_hedge nextEdge;
	/* 0x4 */ unsigned short dist;
	/* 0x6 */ unsigned short traversalFlags;
};

struct navg_clusterPath { // 0xc
	/* 0x0 */ navg_hnode exitNode;
	/* 0x2 */ navg_hnode entryNode;
	/* 0x4 */ navg_hnode nextNode;
	/* 0x6 */ navg_hedge nextEdge;
	/* 0x8 */ unsigned short dist;
	/* 0xa */ unsigned short traversalFlags;
};

struct navg_neighbor { // 0x8
	/* 0x0 */ navg_hnode node;
	/* 0x2 */ navg_hedge edge;
	/* 0x4 */ unsigned short dist;
	/* 0x6 */ unsigned short traversalFlags;
};

struct navg_node { // 0x20
	/* 0x00 */ unsigned short type;
	/* 0x02 */ unsigned short flags;
	/* 0x04 */ unsigned short firstNeighbor;
	/* 0x06 */ short numNeighbors;
	/* 0x08 */ navg_hcluster cluster;
	/* 0x0a */ unsigned short traversalFlags;
	/* 0x0c */ int infolink;
	/* 0x10 */ vec4 centroid;
};

struct navg_cluster { // 0xc
	/* 0x0 */ unsigned short firstNode;
	/* 0x2 */ unsigned short numNodes;
	/* 0x4 */ unsigned short firstPath;
	/* 0x6 */ unsigned short flags;
	/* 0x8 */ navg_hsector sector;
	/* 0xa */ unsigned short pad;
};

struct navg_pathList { // 0x4
	/* 0x0 */ navg_hpath firstPath;
	/* 0x2 */ short numPaths;
};

struct navg_clusterPathList { // 0x4
	/* 0x0 */ navg_hclusterPath firstPath;
	/* 0x2 */ short numPaths;
};

struct navg_sector { // 0xc
	/* 0x0 */ unsigned short firstCluster;
	/* 0x2 */ short numClusters;
	/* 0x4 */ unsigned short firstPartition;
	/* 0x6 */ short numPartitions;
	/* 0x8 */ unsigned short flags;
	/* 0xa */ unsigned short pad;
};

struct navg_partition { // 0x4
	/* 0x0 */ navg_hnode nodeA;
	/* 0x2 */ navg_hnode nodeB;
};

struct navg_newPathElement { // 0x10
	/* 0x0 */ navg_hnode dest;
	/* 0x2 */ navg_hnode through;
	/* 0x4 */ navg_hnode source;
	/* 0x6 */ navg_hedge edge;
	/* 0x8 */ unsigned short dist;
	/* 0xa */ unsigned short flags;
	/* 0xc */ unsigned short entryNode;
	/* 0xe */ short index;
};

struct navg_newPathElement2 { // 0x20
	/* 0x00 */ unsigned int dest;
	/* 0x04 */ unsigned int through;
	/* 0x08 */ unsigned int source;
	/* 0x0c */ unsigned int edge;
	/* 0x10 */ unsigned int dist;
	/* 0x14 */ unsigned int flags;
	/* 0x18 */ unsigned int entryNode;
	/* 0x1c */ int index;
};

struct navg_system { // 0x307c
	/* 0x0000 */ navg_newPathElement repathStack[256];
	/* 0x1000 */ navg_newPathElement2 repathStack2[256];
	/* 0x3000 */ int version;
	/* 0x3004 */ navg_clusterPathList *clusterPaths;
	/* 0x3008 */ navg_pathList *nodePaths2;
	/* 0x300c */ int numClusters;
	/* 0x3010 */ navg_cluster *clusterArray;
	/* 0x3014 */ int numNodes;
	/* 0x3018 */ navg_node *nodeArray;
	/* 0x301c */ int numNeighbors;
	/* 0x3020 */ navg_neighbor *neighborArray;
	/* 0x3024 */ int numEdges;
	/* 0x3028 */ navg_edge *edgeArray;
	/* 0x302c */ int numSectors;
	/* 0x3030 */ navg_sector *sectorArray;
	/* 0x3034 */ int numPartitions;
	/* 0x3038 */ navg_partition *partitionArray;
	/* 0x303c */ int numClusterPaths;
	/* 0x3040 */ navg_clusterPath *clusterPathArray;
	/* 0x3044 */ int numPaths2;
	/* 0x3048 */ navg_path *pathArray2;
	/* 0x304c */ int isStarted;
	/* 0x3050 */ int isLive;
	/* 0x3054 */ int repathStackSize;
	/* 0x3058 */ int repathCurrentNode;
	/* 0x305c */ int numCuboids;
	/* 0x3060 */ int *cuboids;
	/* 0x3064 */ int numSpheres;
	/* 0x3068 */ int *spheres;
	/* 0x306c */ int numCylinders;
	/* 0x3070 */ int *cylinders;
	/* 0x3074 */ int numBoundPaths;
	/* 0x3078 */ int *boundPaths;
};

struct NavigationVars { // 0x50
	/* 0x00 */ vec4 waypointPos;
	/* 0x10 */ vec4 location;
	/* 0x20 */ vec4 targetLoc;
	/* 0x30 */ int command;
	/* 0x34 */ int traversalFlags;
	/* 0x38 */ float toleranceSqr;
	/* 0x3c */ unsigned short edge;
	/* 0x3e */ unsigned short nextNode;
	/* 0x40 */ short pathCurIndex;
	/* 0x42 */ short pathDestIndex;
	/* 0x44 */ float jumpDistance;
	/* 0x48 */ int pad[2];
};

extern navg_system *g_navSys __asm__("g_navSys");

#endif
