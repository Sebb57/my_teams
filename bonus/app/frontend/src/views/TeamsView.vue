<template>
  <div class="view-container">
    <header class="content-header">
      <div class="header-titles">
        <h1>Teams Overview</h1>
        <p>Active in <strong>{{ parsedTeams.length }}</strong> environments.</p>
      </div>
      <button class="action-btn">+ New Team</button>
    </header>

    <section class="teams-grid">
      <TeamCard 
        v-for="(teamData, index) in parsedTeams" 
        :key="index" 
        :team="teamData" 
      />
    </section>
  </div>
</template>

<script setup>
import { ref, onMounted, computed } from 'vue';
import TeamCard from '../components/TeamCard.vue';

const teams = ref([]);

const fetchTeams = async () => {
  const response = [
    {"teams1": {"users" : ["u1", "u2", "u3"], "channels" : [{"name" : "ch67", "id" : "1266253762"},{"name" : "ch1", "id" : "0226203962"}], "open" : false}},
    {"teams2": {"users" : ["u5", "u2", "u3", "u4", "u5", "u2", "u3", "u4"], "channels" : [{"name" : "ch1", "id" : "1266253762"},{"name" : "ch5", "id" : "0226203962"}], "open" : true}},
    {"teams3": {"users" : ["u5", "u2"], "channels" : [{"name" : "ch7", "id" : "1266253762"},{"name" : "ch1", "id" : "0226203962"}], "open" : true}},
    {"teams4": {"users" : ["u5", "u2"], "channels" : [{"name" : "ch5", "id" : "1266253762"},{"name" : "ch1", "id" : "0226203962"}], "open" : true}}
  ];
  teams.value = response;
};

const parsedTeams = computed(() => {
  return teams.value.map(obj => {
    const name = Object.keys(obj)[0];
    const data = obj[name];
    return { name, userCount: data.users.length, isOpen: data.open, channels: data.channels || [] };
  });
});

onMounted(fetchTeams);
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