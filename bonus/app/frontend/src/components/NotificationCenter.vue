<template>
  <div class="notifications-container">
    <transition-group name="notification" tag="div" class="notifications-list">
      <div 
        v-for="notification in notifications" 
        :key="notification.id"
        :class="['notification', `notification-${notification.type}`]"
      >
        <div class="notification-content">
          <span class="icon">
            <span v-if="notification.type === 'success'">✓</span>
            <span v-else-if="notification.type === 'error'">✕</span>
            <span v-else-if="notification.type === 'warning'">⚠</span>
            <span v-else>ℹ</span>
          </span>
          <span class="message">{{ notification.message }}</span>
          <button 
            class="close-btn" 
            @click="() => removeNotification(notification.id)"
            aria-label="Close notification"
          >
            ×
          </button>
        </div>
        <div class="notification-progress">
          <div class="progress-bar"></div>
        </div>
      </div>
    </transition-group>
  </div>
</template>

<script setup>
import { computed } from 'vue';
import { useNotificationsStore } from '@/stores/notifications';

const notificationsStore = useNotificationsStore();
const notifications = computed(() => notificationsStore.notifications);

const removeNotification = (id) => {
  notificationsStore.removeNotification(id);
};
</script>

<style scoped>
.notifications-container {
  position: fixed;
  top: 20px;
  right: 20px;
  z-index: 9999;
  pointer-events: none;
}

.notifications-list {
  display: flex;
  flex-direction: column;
  gap: 12px;
}

.notification {
  background: white;
  border-radius: 8px;
  padding: 16px;
  box-shadow: 0 4px 16px rgba(0, 0, 0, 0.1);
  min-width: 320px;
  max-width: 480px;
  pointer-events: auto;
  border-left: 4px solid #7AAACE;
  overflow: hidden;
}

.notification-info {
  border-left-color: #3498db;
  background: #f0f7ff;
}

.notification-success {
  border-left-color: #27ae60;
  background: #f0fdf4;
}

.notification-warning {
  border-left-color: #f39c12;
  background: #fef3c7;
}

.notification-error {
  border-left-color: #e74c3c;
  background: #fef2f2;
}

.notification-content {
  display: flex;
  align-items: center;
  gap: 12px;
}

.icon {
  flex-shrink: 0;
  width: 24px;
  height: 24px;
  border-radius: 50%;
  display: flex;
  align-items: center;
  justify-content: center;
  font-weight: bold;
  font-size: 14px;
  color: white;
}

.notification-info .icon {
  background: #3498db;
}

.notification-success .icon {
  background: #27ae60;
}

.notification-warning .icon {
  background: #f39c12;
}

.notification-error .icon {
  background: #e74c3c;
}

.message {
  flex: 1;
  color: #2c3e50;
  font-size: 14px;
  line-height: 1.4;
}

.close-btn {
  flex-shrink: 0;
  background: none;
  border: none;
  color: #7AAACE;
  cursor: pointer;
  font-size: 20px;
  padding: 0;
  display: flex;
  align-items: center;
  justify-content: center;
  transition: color 0.2s;
}

.close-btn:hover {
  color: #355872;
}

.notification-progress {
  height: 3px;
  background: rgba(122, 170, 206, 0.2);
  margin-top: 8px;
  border-radius: 2px;
  overflow: hidden;
}

.progress-bar {
  height: 100%;
  background: linear-gradient(90deg, #7AAACE, #355872);
  animation: progress 4s ease-out forwards;
  border-radius: 2px;
}

@keyframes progress {
  from {
    width: 100%;
  }
  to {
    width: 0%;
  }
}

/* Transition animations */
.notification-enter-active,
.notification-leave-active {
  transition: all 0.3s ease;
}

.notification-enter-from {
  opacity: 0;
  transform: translateX(100%);
}

.notification-leave-to {
  opacity: 0;
  transform: translateX(100%);
}
</style>
