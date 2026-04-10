<template>
  <div class="view-container">
    <header class="content-header">
      <div class="header-titles">
        <h1>Teams Overview</h1>
        <p>Active in <strong>{{ teams.length }}</strong> environments.</p>
      </div>
      <button class="action-btn" @click="promptCreateTeam">+ New Team</button>
    </header>

    <section class="teams-grid">
      <TeamCard 
        v-for="team in teams" 
        :key="team.uuid" 
        :team="team" 
      />
    </section>
  </div>
</template>

<script setup>
import { ref, onMounted, watch } from 'vue';
import TeamCard from '../components/TeamCard.vue';
import { useSocketStore } from '@/stores/socket';

const socketStore = useSocketStore();
const teams = ref([]);

const fetchTeams = () => {
  // If the socket isn't open yet, don't send commands.
  if (!socketStore.isConnected) return;

  teams.value = [];
  socketStore.execute('use'); 
  socketStore.execute('list');
};

// 2. Listen for incoming messages
watch(() => socketStore.lastMessage, (msg) => {
  if (!msg) return;

  // Inside Teams.vue watch
  if (msg.code === "200" && (msg.message === "TEAM" || msg.message === "TEAM_CREATED")) {
    const teamData = {
      uuid: msg.data[0],
      name: msg.data[1],
      description: msg.data[2] || '',
      users: [],    // Initialize as empty array
      channels: []  // Initialize as empty array
    };
    
    if (!teams.value.find(t => t.uuid === teamData.uuid)) {
      teams.value.push(teamData);
    }
  }

  // Handle Errors
  if (parseInt(msg.code) >= 400) {
    alert(`Error: ${msg.message}`);
  }
});

// 3. CRITICAL: Watch for the connection becoming ready
watch(() => socketStore.isConnected, (connected) => {
  if (connected) {
    console.log("Socket ready, fetching teams...");
    fetchTeams();
  }
});

const promptCreateTeam = () => {
  const name = window.prompt("Enter Team Name:");
  if (!name) return;
  const description = window.prompt("Enter Team Description:");
  if (!description) return;

  socketStore.execute(`create "${name}" "${description}"`);
};

onMounted(() => {
  if (socketStore.isConnected) {
    fetchTeams();
  }
});
</script>

<style scoped>
.view-container { animation: fadeIn 0.3s ease; }
.content-header { display: flex; justify-content: space-between; align-items: flex-end; margin-bottom: 40px; }
h1 { color: #355872; font-size: 32px; font-weight: 800; margin: 0; }
p { color: #7AAACE; margin-top: 4px; }
.teams-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(380px, 1fr)); gap: 32px; }
.action-btn { background: #355872; color: white; border: none; padding: 10px 20px; border-radius: 8px; font-weight: 600; cursor: pointer; }

@keyframes fadeIn { from { opacity: 0; transform: translateY(10px); } to { opacity: 1; transform: translateY(0); } }
</style>