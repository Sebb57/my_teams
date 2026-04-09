<template>
  <div class="view-container">
    <header class="content-header">
      <h1>Direct Messages</h1>
    </header>

    <div class="chat-layout">
      <div class="search-section">
        <div class="search-bar">
          <span class="search-icon">🔍</span>
          <input 
            type="text" 
            v-model="searchQuery" 
            placeholder="Search people to message..." 
          />
        </div>
        
        <div v-if="searchQuery" class="search-results">
          <div 
            v-for="user in filteredUsers" 
            :key="user.id" 
            class="user-result"
            @click="startChat(user)"
          >
            <div class="user-avatar" :style="{ background: user.color }">{{ user.name[0] }}</div>
            <span class="user-name">{{ user.name }}</span>
            <span class="online-status">Available</span>
          </div>
        </div>
      </div>

      <div class="recent-chats">
        <h3 class="section-label">Recent Conversations</h3>
        <div v-for="chat in recentChats" :key="chat.id" class="chat-item">
          <div class="chat-avatar" :style="{ background: chat.color }">{{ chat.name[0] }}</div>
          <div class="chat-info">
            <p class="chat-name">{{ chat.name }}</p>
            <p class="chat-preview">{{ chat.lastMessage }}</p>
          </div>
          <span class="chat-time">{{ chat.time }}</span>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue';

const searchQuery = ref('');
const allUsers = [
  { id: 1, name: 'Alex Smith', color: '#7AAACE' },
  { id: 2, name: 'Jordan Lee', color: '#355872' },
  { id: 3, name: 'Sarah Connor', color: '#9CD5FF' }
];

const recentChats = [
  { id: 2, name: 'Jordan Lee', lastMessage: 'The report is ready for review.', time: '10:45 AM', color: '#355872' },
  { id: 3, name: 'Sarah Connor', lastMessage: 'See you at the meeting!', time: 'Yesterday', color: '#9CD5FF' }
];

const filteredUsers = computed(() => {
  return allUsers.filter(u => u.name.toLowerCase().includes(searchQuery.value.toLowerCase()));
});

const startChat = (user) => {
  console.log("Starting chat with:", user.name);
  searchQuery.value = '';
};
</script>

<style scoped>
.chat-layout { max-width: 700px; margin-top: 20px; }

/* Search Bar */
.search-bar {
  background: white;
  display: flex;
  align-items: center;
  padding: 12px 18px;
  border-radius: 12px;
  border: 1px solid rgba(122, 170, 206, 0.3);
  margin-bottom: 10px;
}
.search-bar input {
  border: none;
  outline: none;
  flex: 1;
  margin-left: 12px;
  font-size: 15px;
  color: #355872;
}
.search-icon { color: #7AAACE; }

/* Search Results Dropdown */
.search-results {
  background: white;
  border-radius: 12px;
  border: 1px solid rgba(122, 170, 206, 0.3);
  overflow: hidden;
  margin-bottom: 30px;
  box-shadow: 0 10px 25px rgba(53, 88, 114, 0.1);
}
.user-result {
  display: flex;
  align-items: center;
  padding: 12px 18px;
  cursor: pointer;
  transition: background 0.2s;
}
.user-result:hover { background: #F7F8F0; }

/* Recent Chat List */
.section-label { font-size: 12px; text-transform: uppercase; color: #7AAACE; letter-spacing: 1px; margin: 30px 0 15px 0; }
.chat-item {
  background: white;
  padding: 16px;
  border-radius: 12px;
  display: flex;
  align-items: center;
  margin-bottom: 12px;
  cursor: pointer;
  border: 1px solid transparent;
  transition: all 0.2s;
}
.chat-item:hover { border-color: #7AAACE; transform: translateY(-2px); }

.chat-avatar, .user-avatar {
  width: 40px;
  height: 40px;
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  color: white;
  font-weight: 800;
  margin-right: 15px;
}

.chat-info { flex: 1; }
.chat-name { font-weight: 700; color: #355872; margin: 0; }
.chat-preview { font-size: 13px; color: #7AAACE; margin: 2px 0 0 0; }
.chat-time { font-size: 11px; color: #9CD5FF; font-weight: 600; }
</style>