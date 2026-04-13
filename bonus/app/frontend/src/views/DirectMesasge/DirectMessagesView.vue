<template>
  <div class="view-container">
    <div class="chat-layout">
      <aside class="sidebar">
        <div class="search-box">
          <input type="text" v-model="searchQuery" placeholder="Search messages..." />
        </div>
        
        <div class="user-list">
          <UserItem 
            v-for="user in filteredUsers" 
            :key="user.uuid"
            :user="user"
            :active="selectedUser?.uuid === user.uuid"
            @select="handleUserSelect(user)"
          />
        </div>
      </aside>

      <main class="content">
        <ChatWindow 
          v-if="selectedUser"
          :user="selectedUser"
          :messages="currentMessages"
          @send="onSendMessage"
        />
        <div v-else class="empty-state">
          <div class="illustration">💬</div>
          <h3>Your Messages</h3>
          <p>Select a contact from the left to start a conversation.</p>
        </div>
      </main>
    </div>
  </div>
</template>

<script setup>
import { ref, computed, onMounted, watch } from 'vue';
import { useSocketStore } from '@/stores/socket';
import UserItem from './UserItem.vue';
import ChatWindow from './ChatWindow.vue';

const socketStore = useSocketStore();
const searchQuery = ref('');
const users = ref([]);
const selectedUser = ref(null);
const currentMessages = ref([]);

const filteredUsers = computed(() => {
  return users.value.filter(u => u.name.toLowerCase().includes(searchQuery.value.toLowerCase()));
});

const handleUserSelect = (user) => {
  selectedUser.value = user;
  currentMessages.value = [];
  socketStore.execute(`messages|${user.uuid}`);
};

const onSendMessage = (text) => {
  socketStore.execute(`send|${selectedUser.value.uuid}|${text}`);
  currentMessages.value.push({
    sender: 'me',
    text: text,
    timestamp: Date.now() / 1000
  });
};

watch(() => socketStore.lastMessage, (msg) => {
  if (!msg) return;

  if (msg.code === "200" && msg.message === "USER") {
    const userData = { uuid: msg.data[0], name: msg.data[1], status: msg.data[2] };
    if (!users.value.find(u => u.uuid === userData.uuid)) users.value.push(userData);
  }

  if (msg.code === "200" && msg.message === "MSG") {
    currentMessages.value.push({
      sender: msg.data[0] === selectedUser.value?.uuid ? 'them' : 'me',
      timestamp: msg.data[1],
      text: msg.data[2]
    });
  }

  if (msg.message === "MSG_RECEIVED" && msg.data[0] === selectedUser.value?.uuid) {
    currentMessages.value.push({ sender: 'them', text: msg.data[1], timestamp: Date.now() / 1000 });
  }
});

onMounted(() => socketStore.execute('users'));
</script>

<style>
/* Global palette mapping */
:root {
  --deep-blue: #355872;
  --mid-blue: #7AAACE;
  --sky-blue: #9CD5FF;
  --off-white: #F7F8F0;
  --pure-white: #ffffff;
  --text-main: #2c3e50;
  --text-muted: #6b7c93;
}

.view-container {
  height: 90vh;
  max-width: 1200px;
  margin: 20px auto;
  padding: 0 20px;
}

.chat-layout {
  display: flex;
  height: 100%;
  gap: 24px;
}

.sidebar {
  width: 320px;
  display: flex;
  flex-direction: column;
  gap: 20px;
}

.search-box input {
  width: 80%;
  padding: 12px 16px;
  border-radius: 12px;
  border: 1px solid #ddd;
  background: var(--pure-white);
  outline: none;
}

.user-list {
  flex: 1;
  overflow-y: auto;
}

.content {
  flex: 1;
  height: 100%;
}

.empty-state {
  height: 100%;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  background: var(--off-white);
  border-radius: 16px;
  color: var(--text-muted);
  border: 2px dashed #ddd;
}

.illustration { font-size: 4rem; margin-bottom: 1rem; }
</style>