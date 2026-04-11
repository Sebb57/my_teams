<template>
  <div class="view-container">
    <header class="content-header">
      <div class="header-titles">
        <h1>Teams Overview</h1>
        <p>Active in <strong>{{ teams.length }}</strong> environments.</p>
      </div>
      <div class="button-group">
        <button class="action-btn" @click="promptCreateTeam">+ New Team</button>
        <button class="logout-btn" @click="handleLogout">Logout</button>
      </div>
    </header>

    <section class="teams-grid">
      <TeamCard 
        v-for="team in teams" 
        :key="team.uuid" 
        :team="team" 
      />
      
      <div v-if="teams.length === 0 && socketStore.isConnected" class="empty-state">
        <p>No teams found. Click "+ New Team" to get started.</p>
      </div>
    </section>
  </div>
</template>

<script setup>
import { ref, onMounted, watch } from 'vue';
import { useRouter, useRoute } from 'vue-router';
import TeamCard from '../components/TeamCard.vue';
import { useSocketStore } from '@/stores/socket';

const router = useRouter();
const route = useRoute();
const socketStore = useSocketStore();
const teams = ref([]);

const fetchTeams = () => {
  if (!socketStore.isConnected) return;
  
  console.log("TeamsView: Requesting list...");
  teams.value = [];
  socketStore.execute('list');
};

// Fetch teams when route becomes active (route-driven, not context-driven)
watch(() => route.name, (routeName) => {
  if (routeName === 'teams-overview') {
    fetchTeams();
  }
}, { immediate: true });

// Listen for incoming messages for team data
watch(() => socketStore.lastMessage, (msg) => {
  if (!msg) return;

  // Handle Team Data
  if (msg.code === "200" && (msg.message === "TEAM" || msg.message === "TEAM_CREATED")) {
    const teamData = {
      uuid: msg.data[0],
      name: msg.data[1],
      description: msg.data[2] || '',
      channels: []
    };
    
    // Prevent duplicates
    if (!teams.value.find(t => t.uuid === teamData.uuid)) {
      teams.value.push(teamData);
    }
  }

  // Handle Errors
  if (parseInt(msg.code) >= 400) {
    console.error(`C++ Error: ${msg.message}`);
  }
});

// Auto-fetch when connection is established
watch(() => socketStore.isConnected, (connected) => {
  if (connected && route.name === 'teams-overview') {
    fetchTeams();
  }
});

const promptCreateTeam = () => {
  const name = window.prompt("Enter Team Name:");
  if (!name) return;
  const description = window.prompt("Enter Team Description:");
  
  socketStore.execute(`create|${name}|${description || ''}`);
};

const handleLogout = () => {
    socketStore.logout();
    router.push("/login");
};

onMounted(() => {
  if (socketStore.isConnected) fetchTeams();
});
</script>

<style scoped>
.view-container { 
  animation: fadeIn 0.3s ease-out; 
}

.content-header { 
  display: flex; 
  justify-content: space-between; 
  align-items: flex-end; 
  margin-bottom: 40px; 
}

.button-group {
  display: flex;
  gap: 12px;
}

h1 { color: #355872; font-size: 32px; font-weight: 800; margin: 0; }
p { color: #7AAACE; margin-top: 4px; }

.teams-grid { 
  display: grid; 
  grid-template-columns: repeat(auto-fill, minmax(350px, 1fr)); 
  gap: 24px; 
}

.action-btn { 
  background: #355872; 
  color: white; 
  border: none; 
  padding: 10px 20px; 
  border-radius: 8px; 
  font-weight: 600; 
  cursor: pointer; 
  transition: transform 0.1s, background 0.2s;
}

.action-btn:hover { background: #456d8c; }
.action-btn:active { transform: scale(0.95); }

.logout-btn { 
  background: #fdf2f2; 
  color: #e74c3c; 
  border: 1px solid #fadbd8; 
  padding: 10px 20px; 
  border-radius: 8px; 
  font-weight: 600; 
  cursor: pointer; 
  transition: all 0.2s;
}

.logout-btn:hover { background: #e74c3c; color: white; }

.empty-state {
  grid-column: 1 / -1;
  text-align: center;
  padding: 60px;
  background: white;
  border-radius: 12px;
  border: 2px dashed #e1e8ed;
  color: #7AAACE;
}

@keyframes fadeIn { 
  from { opacity: 0; transform: translateY(10px); } 
  to { opacity: 1; transform: translateY(0); } 
}
</style>