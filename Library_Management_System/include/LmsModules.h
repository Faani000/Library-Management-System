#ifndef LMS_MODULES_H
#define LMS_MODULES_H

#include "BookCollectionList.h"
#include "BookHashTable.h"
#include "BookPrerequisiteGraph.h"
#include "BookRequestQueue.h"
#include "BorrowingSessionList.h"
#include "CircularBookRotation.h"
#include "PriorityBookQueue.h"
#include "ReturnedBookStack.h"
#include <string>

int lmsReadInt(const std::string& prompt);
std::string lmsReadLine(const std::string& prompt, bool allowEmpty = false);

void runLab02Stack(ReturnedBookStack& pile);
void runLab03Queue(BookRequestQueue& queue);
void runLab04PriorityQueue(PriorityBookQueue& pq);
void runLab05CollectionList(BookCollectionList& list);
void runLab06CircularRotation(CircularBookRotation& circle);
void runLab07BorrowingSession(BorrowingSessionList& session);
void runLab09HashTable(BookHashTable& library);
void runLab10PrerequisiteGraph(BookPrerequisiteGraph& prereqGraph);

#endif
