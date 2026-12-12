#pragma once
#include <freertos/FreeRTOS.h>
struct StaticQueue_t {
  size_t capacity = 0, elementSize = 0;
  std::deque<std::vector<uint8_t>> values;
};
using QueueHandle_t = StaticQueue_t *;
inline QueueHandle_t xQueueCreateStatic(size_t count,size_t element,uint8_t *,StaticQueue_t *state) {
  state->capacity=count; state->elementSize=element; state->values.clear(); return state;
}
inline int xQueueSend(QueueHandle_t queue,const void *data,int) {
  if (queue->values.size() >= queue->capacity) return 0;
  const uint8_t *bytes=static_cast<const uint8_t *>(data);
  queue->values.emplace_back(bytes,bytes+queue->elementSize); return pdTRUE;
}
inline int xQueueReceive(QueueHandle_t queue,void *data,int) {
  if (queue->values.empty()) return 0;
  memcpy(data,queue->values.front().data(),queue->elementSize);
  queue->values.pop_front(); return pdTRUE;
}
