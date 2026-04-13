<template>
  <div class="view-container">
    <header class="content-header">
      <div class="header-titles">
        <button @click="$router.back()" class="back-link">← Back to Teams</button>
        <h1>{{ teamInfo.name || 'Loading Team...' }}</h1>
        <p><strong>Description:</strong> {{ teamInfo.description || 'Fetching details...' }}</p>
        <p class="meta-info">Environment ID: <code>{{ $route.params.teamUuid }}</code></p>
      </div>
      <button class="action-btn" @click="promptCreateChannel">+ New Channel</button>
    </header>

    <section class="channels-list">
        <ChannelCard 
            v-for="channel in channels" 
            :key="channel.uuid" 
            :channel="channel" 
        />
        
        <div v-if="channels.length === 0" class="empty-state">
            <p>No channels found. Create one to start talking!</p>
        </div>
    </section>
  </div>
</template>

<script setup>
import { ref, reactive, onMounted, watch } from 'vue';
import { useRoute } from 'vue-router';
import { useSocketStore } from '@/stores/socket';
import ChannelCard from '../components/ChannelCard.vue';

const route = useRoute();
const socketStore = useSocketStore();

const channels = ref([]);
const teamInfo = reactive({
  name: '',
  description: ''
});

const loadPageData = async () => {
  channels.value = [];
  // Context is already synced by router guard, just request data
  socketStore.execute('list');
  socketStore.execute('info');
};

// Watch route params to reload when team changes
watch(() => route.params.teamUuid, () => {
  loadPageData();
});

// Listen for incoming messages
watch(() => socketStore.lastMessage, (msg) => {
  if (!msg) return;

  // Handle Team Info (Response to 'info')
  if (msg.code === "200" && msg.message === "TEAM") {
    teamInfo.name = msg.data[1];
    teamInfo.description = msg.data[2];
  }

  // Handle Channel List (Response to 'list')
  if (msg.code === "200" && (msg.message === "CHANNEL" || msg.message === "CHANNEL_CREATED")) {
    const channelData = {
      uuid: msg.data[0],
      name: msg.data[1],
      description: msg.data[2]
    };
    if (!channels.value.find(c => c.uuid === channelData.uuid)) {
      channels.value.push(channelData);
    }
  }
});

const promptCreateChannel = () => {
  const name = window.prompt("Channel Name:");
  if (!name) return;
  const desc = window.prompt("Channel Description:");
  socketStore.execute(`create|${name}|${desc}`);
};

onMounted(() => {
  if (socketStore.isConnected) loadPageData();
});
</script>

<style scoped>
.view-container {
  padding: 48px;
  height: 100vh;
  overflow-y: auto;
}
/* Inherit Dashboard Header Styles */
.content-header {
  display: flex;
  justify-content: space-between;
  align-items: flex-end;
  margin-bottom: 40px;
}

.back-link {
  background: none;
  border: none;
  color: #7AAACE;
  font-weight: 600;
  cursor: pointer;
  padding: 0;
  margin-bottom: 8px;
  display: block;
  transition: color 0.2s;
}

.back-link:hover { color: #355872; }

h1 { color: #355872; font-size: 32px; font-weight: 800; margin: 0; }
p { color: #7AAACE; margin: 4px 0 0 0; }

/* Full Width List Layout */
.channels-list {
  display: flex;
  flex-direction: column;
  gap: 16px;
  width: 100%;
}

.channel-full-card {
  background: #ffffff;
  border-radius: 12px;
  border: 1px solid rgba(122, 170, 206, 0.2);
  padding: 20px 28px;
  display: flex;
  justify-content: space-between;
  align-items: center;
  cursor: pointer;
  transition: all 0.2s ease;
}

.channel-full-card:hover {
  border-color: #7AAACE;
  transform: translateX(4px);
  box-shadow: 0 4px 12px rgba(53, 88, 114, 0.05);
}

.channel-main-info {
  display: flex;
  align-items: center;
  gap: 20px;
}

.channel-icon-bg {
  background: #f0f4f8;
  color: #7AAACE;
  width: 44px;
  height: 44px;
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  font-weight: 800;
  font-size: 20px;
}

.text-group h3 {
  margin: 0;
  color: #355872;
  font-size: 18px;
  font-weight: 700;
}

.text-group p {
  margin: 2px 0 0 0;
  color: #7AAACE;
  font-size: 14px;
}

.channel-meta {
  display: flex;
  align-items: center;
  gap: 24px;
}

.ref-tag {
  background: #F7F8F0;
  color: #7AAACE;
  padding: 4px 10px;
  border-radius: 6px;
  font-family: monospace;
  font-size: 12px;
  font-weight: 600;
}

.arrow-icon {
  color: #9CD5FF;
  font-size: 20px;
  font-weight: bold;
}

.empty-state {
  text-align: center;
  padding: 60px;
  color: #7AAACE;
  background: rgba(255,255,255,0.5);
  border-radius: 12px;
  border: 2px dashed rgba(122, 170, 206, 0.2);
}

.action-btn {
  background: #355872;
  color: white;
  border: none;
  padding: 12px 24px;
  border-radius: 8px;
  font-weight: 600;
  cursor: pointer;
  transition: background 0.2s;
}

.meta-info {
  font-size: 11px;
  opacity: 0.7;
  margin-top: 8px;
}
code {
  background: rgba(0,0,0,0.05);
  padding: 2px 4px;
  border-radius: 4px;
}

.action-btn:hover { background: #7AAACE; }
</style>