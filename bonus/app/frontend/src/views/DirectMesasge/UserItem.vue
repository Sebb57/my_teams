<template>
  <div 
    class="user-item" 
    :class="{ active }" 
    @click="$emit('select')"
  >
    <div class="avatar">
      {{ user.name[0].toUpperCase() }}
      <span class="status-indicator" :class="user.status"></span>
    </div>
    <div class="user-meta">
      <span class="name">{{ user.name }}</span>
      <span class="status-text">{{ user.status }}</span>
    </div>
  </div>
</template>

<script setup>
defineProps({
  user: { type: Object, required: true },
  active: { type: Boolean, default: false }
});
defineEmits(['select']);
</script>

<style scoped>
.user-item {
  display: flex;
  align-items: center;
  padding: 12px 16px;
  cursor: pointer;
  transition: all 0.2s ease;
  border-radius: 10px;
  margin-bottom: 4px;
  gap: 12px;
  position: relative;
}

.user-item:hover {
  background-color: var(--off-white);
}

.user-item.active {
  background-color: var(--sky-blue);
}

.avatar {
  width: 42px;
  height: 42px;
  background: var(--deep-blue);
  color: white;
  border-radius: 50%;
  display: flex;
  align-items: center;
  justify-content: center;
  font-weight: bold;
  position: relative;
  flex-shrink: 0;
}

.status-indicator {
  position: absolute;
  bottom: 2px;
  right: 2px;
  width: 10px;
  height: 10px;
  border-radius: 50%;
  border: 2px solid white;
}

.status-indicator.online { background: #27ae60; }
.status-indicator.offline { background: #bdc3c7; }

.user-meta {
  display: flex;
  flex-direction: column;
  flex: 1;
  min-width: 0;
}

.name {
  font-weight: 600;
  color: var(--text-main);
  font-size: 0.95rem;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.status-text {
  font-size: 0.75rem;
  color: var(--text-muted);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}
</style>