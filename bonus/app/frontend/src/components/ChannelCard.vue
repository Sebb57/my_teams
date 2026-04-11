<template>
  <div class="channel-card" @click="enterChannel">
    <div class="channel-content">
      <div class="status-indicator"></div>
      <div class="channel-main">
        <div class="channel-header">
          <span class="hash">#</span>
          <h3 class="channel-name">{{ channel.name }}</h3>
        </div>
        <p class="channel-desc">{{ channel.description }}</p>
      </div>
      <div class="channel-meta">
        <span class="id-badge">ID: {{ channel.uuid.split('-')[0] }}</span>
        <div class="action-arrow">→</div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { useRouter } from 'vue-router';

const props = defineProps({
  channel: { type: Object, required: true }
});

const router = useRouter();

const enterChannel = () => {
  router.push({
    name: 'channel',
    params: { id: props.channel.uuid },
    query: { name: props.channel.name }
  });
};
</script>

<style scoped>
.channel-card {
  background: #ffffff;
  border-radius: 12px;
  border: 1px solid rgba(122, 170, 206, 0.2);
  margin-bottom: 12px;
  cursor: pointer;
  transition: all 0.2s ease;
  width: 100%;
}

.channel-card:hover {
  border-color: #7AAACE;
  transform: translateX(4px);
  box-shadow: 0 4px 12px rgba(53, 88, 114, 0.05);
}

.channel-content {
  display: flex;
  align-items: center;
  padding: 16px 24px;
  gap: 20px;
}

.status-indicator {
  width: 4px;
  height: 32px;
  background: #9CD5FF;
  border-radius: 2px;
  opacity: 0.5;
}

.channel-card:hover .status-indicator {
  background: #355872;
  opacity: 1;
}

.channel-main {
  flex: 1;
}

.channel-header {
  display: flex;
  align-items: center;
  gap: 8px;
}

.hash {
  color: #7AAACE;
  font-weight: 800;
  font-size: 1.1rem;
}

.channel-name {
  color: #355872;
  margin: 0;
  font-size: 1.1rem;
  font-weight: 700;
}

.channel-desc {
  color: #7AAACE;
  font-size: 0.85rem;
  margin: 4px 0 0 0;
}

.channel-meta {
  display: flex;
  align-items: center;
  gap: 16px;
}

.id-badge {
  font-family: monospace;
  font-size: 11px;
  background: #F7F8F0;
  color: #7AAACE;
  padding: 4px 8px;
  border-radius: 4px;
}

.action-arrow {
  color: #9CD5FF;
  font-weight: bold;
  font-size: 1.2rem;
  transition: transform 0.2s;
}

.channel-card:hover .action-arrow {
  color: #355872;
  transform: translateX(2px);
}
</style>