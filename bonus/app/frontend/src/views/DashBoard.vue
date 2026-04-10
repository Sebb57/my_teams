<template>
  <div class="dashboard-layout">
    <aside class="sidebar">
      <div class="sidebar-header">
        <span class="logo-text">MyTeams</span>
      </div>
      
    <nav class="nav-menu">
      <router-link to="/dashboard/teams" class="nav-item" active-class="active">
        <span class="nav-icon">▤</span> Dashboard
      </router-link>
      
      <router-link to="/dashboard/chat" class="nav-item" active-class="active">
        <span class="nav-icon">🗨</span> Chat
      </router-link>
    </nav>

    </aside>

    <main class="main-content">
      <router-view />
    </main>
  </div>
</template>

<script setup>
import { onMounted, watch } from 'vue';
import { useRouter } from 'vue-router';
import { useSocketStore } from '@/stores/socket';

const router = useRouter();
const socketStore = useSocketStore();

onMounted(() => {
  socketStore.execute('/list');
});

// Global Message Listener
watch(() => socketStore.lastMessage, (msg) => {
  if (!msg) return;

  // Handle Logout Event or Response
  if (msg.message === "LOGOUT" || (msg.code === "200" && msg.raw?.includes("logout"))) {
    socketStore.socket?.close();
    router.push('/login');
  }

  // Handle Context Info Updates
  if (msg.message === "INFO") {
     console.log("Current Context Details:", msg.data);
  }
});
</script>

<style scoped>
.dashboard-layout {
  display: flex;
  min-height: 100vh;
  background-color: #F7F8F0;
  font-family: 'Inter', sans-serif;
  color: #2c3e50;
}

.sidebar {
  width: 260px;
  background-color: #355872;
  color: #ffffff;
  display: flex;
  flex-direction: column;
  padding: 32px 20px;
  position: sticky;
  top: 0;
  height: 100vh;
}

.sidebar-header {
  display: flex;
  align-items: center;
  gap: 12px;
  margin-bottom: 48px;
}

.logo-box {
  background: #9CD5FF;
  color: #355872;
  font-weight: 900;
  width: 36px;
  height: 36px;
  border-radius: 8px;
  display: flex;
  align-items: center;
  justify-content: center;
}

.logo-text { font-size: 20px; font-weight: 800; letter-spacing: -0.5px; }

.nav-menu { flex-grow: 1; }

.nav-item {
  text-decoration: none;
  display: flex;
  padding: 12px 16px;
  border-radius: 8px;
  margin-bottom: 4px;
  cursor: pointer;
  transition: all 0.2s;
  color: #7AAACE;
  font-weight: 600;
  align-items: center;
  gap: 12px;
}

.nav-item.active {
  background: rgba(156, 213, 255, 0.1);
  color: #9CD5FF;
}

.nav-item:hover:not(.active) { color: #ffffff; background: rgba(255, 255, 255, 0.05); }

.main-content { flex: 1; padding: 48px; }

.content-header {
  display: flex;
  justify-content: space-between;
  align-items: flex-end;
  margin-bottom: 40px;
}

h1 { color: #355872; font-size: 32px; font-weight: 800; margin: 0; }
p { color: #7AAACE; margin: 4px 0 0 0; }

.action-btn {
  background: #355872;
  color: white;
  border: none;
  padding: 10px 20px;
  border-radius: 8px;
  font-weight: 600;
  cursor: pointer;
  transition: background 0.2s;
}

.action-btn:hover { background: #7AAACE; }

.teams-grid {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(380px, 1fr));
  gap: 32px;
}
</style>