<template>
  <div class="team-card" @click="enterTeam">
    <div class="card-header">
      <div class="title-area">
        <h3 class="team-name">{{ team.name }}</h3>
        <p class="team-desc">{{ team.description }}</p>
      </div>
      <div class="action-arrow">→</div>
    </div>
  </div>
</template>

<script setup>
import { useRouter } from 'vue-router';

const props = defineProps({
  team: { type: Object, required: true }
});

const router = useRouter();

const enterTeam = () => {
  // Context sync is handled automatically by router.afterEach guard
  // Just navigate - the router will ensure context is synced before the component renders
  router.push({ 
    name: 'team-details', 
    params: { teamUuid: props.team.uuid } 
  });
};
</script>

<style scoped>
.team-card {
  background: #ffffff;
  border-radius: 12px;
  border: 1px solid rgba(122, 170, 206, 0.3);
  padding: 24px;
  cursor: pointer;
  transition: all 0.2s ease;
}
.team-card:hover {
  transform: translateY(-2px);
  border-color: #7AAACE;
  box-shadow: 0 6px 16px rgba(53, 88, 114, 0.08);
}
.team-name { color: #355872; margin: 0; font-size: 1.2rem; }
.team-desc { color: #7AAACE; font-size: 0.9rem; margin-top: 4px; }
.action-arrow { color: #9CD5FF; font-size: 1.5rem; }
</style>
