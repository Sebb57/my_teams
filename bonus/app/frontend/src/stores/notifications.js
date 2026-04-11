import { defineStore } from 'pinia';
import { ref } from 'vue';

export const useNotificationsStore = defineStore('notifications', () => {
  const notifications = ref([]);
  const unreadMessages = ref({});
  
  let notificationId = 0;

  // Add a notification toast
  function addNotification(message, type = 'info', duration = 4000) {
    const id = notificationId++;
    const notification = {
      id,
      message,
      type, // 'info', 'success', 'warning', 'error'
      createdAt: Date.now()
    };

    notifications.value.push(notification);

    // Auto-remove after duration
    if (duration > 0) {
      setTimeout(() => {
        removeNotification(id);
      }, duration);
    }

    return id;
  }

  function removeNotification(id) {
    notifications.value = notifications.value.filter(n => n.id !== id);
  }

  function clearNotifications() {
    notifications.value = [];
  }

  // Track unread messages per user
  function incrementUnread(userId) {
    unreadMessages.value[userId] = (unreadMessages.value[userId] || 0) + 1;
  }

  function clearUnread(userId) {
    delete unreadMessages.value[userId];
  }

  function getUnreadCount(userId) {
    return unreadMessages.value[userId] || 0;
  }

  function getTotalUnread() {
    return Object.values(unreadMessages.value).reduce((sum, count) => sum + count, 0);
  }

  return {
    notifications,
    unreadMessages,
    addNotification,
    removeNotification,
    clearNotifications,
    incrementUnread,
    clearUnread,
    getUnreadCount,
    getTotalUnread
  };
});
