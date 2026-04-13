<template>
  <div class="dashboard-layout">
    <aside class="sidebar">
      <div class="sidebar-header">
        <div class="logo-icon">M</div>
        <span class="logo-text">MyTeams</span>
      </div>
      
      <nav class="nav-menu">
        <router-link 
          to="/dashboard/teams" 
          class="nav-item" 
          active-class="active"
        >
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
import { watch } from 'vue';
import { useRouter } from 'vue-router';
import { useSocketStore } from '@/stores/socket';

const router = useRouter();
const socketStore = useSocketStore();

// Global Message Listener for logout and context updates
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
/* Update these specific classes in your DashboardLayout.vue */
.dashboard-layout {
  display: flex;
  height: 100vh; /* Fixed height, no page-level scroll */
  overflow: hidden; /* Prevent double scrollbars */
  background-color: #F7F8F0;
}

.sidebar {
  width: 260px;
  flex-shrink: 0; /* Don't let it squish */
  background-color: #355872;
  height: 100vh;
}

.main-content {
  flex: 1;
  height: 100vh;
  position: relative; /* Anchor for absolute/fixed children */
  overflow: hidden;    /* Keep the layout tight */
  padding: 0;
}

/* Sidebar Header & Logo Polish */
.sidebar-header {
  display: flex;
  align-items: center;
  gap: 14px;
  margin-bottom: 48px;
  padding-left: 4px; /* Align slightly with nav items */
}

.logo-icon {
  background: var(--sky-blue, #9CD5FF);
  color: var(--deep-blue, #355872);
  font-weight: 900;
  width: 40px;
  height: 40px;
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 22px;
  /* Make it pop with a subtle glow */
  box-shadow: 0 4px 12px rgba(156, 213, 255, 0.3);
  flex-shrink: 0;
}

.logo-text {
  font-size: 22px;
  font-weight: 800;
  letter-spacing: -0.5px;
  color: #ffffff;
  /* Text shadow adds a bit of depth */
  text-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);
}

/* Optional: Add a divider to separate branding from navigation */
.sidebar::after {
  content: "";
  position: absolute;
  top: 110px;
  left: 20px;
  right: 20px;
  height: 1px;
  background: rgba(255, 255, 255, 0.05);
}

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