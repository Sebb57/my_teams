<template>
  <div class="channel-view">
    <header class="channel-header">
      <div class="header-left">
        <button @click="$router.back()" class="back-link">
          <span class="arrow">←</span> Back
        </button>
        <div class="title-group">
          <span class="hash">#</span>
          <h1>{{ $route.query.name || 'General' }}</h1>
        </div>
      </div>
      <div class="header-right">
        <span class="thread-count">{{ threads.length }} Discussions</span>
      </div>
    </header>

    <div class="content-wrapper">
      <div class="compose-section">
        <div class="compose-card">
          <div class="input-stack">
            <input 
              v-model="newThreadTitle" 
              type="text" 
              placeholder="Start a new discussion title..." 
              class="title-input"
            />
            <textarea 
              v-model="newThreadDesc" 
              placeholder="Description"
              class="desc-input"
            ></textarea>
            <div class="compose-footer">
              <button 
                @click="handleCreateThread" 
                class="post-btn"
                :disabled="!newThreadTitle.trim()"
              >
                Post Discussion
              </button>
            </div>
          </div>
        </div>
      </div>

      <div class="threads-list">
        <div 
          v-for="thread in threads" 
          :key="thread.uuid" 
          class="thread-card" 
          @click="enterThread(thread)"
        >
          <div class="thread-accent"></div>
          <div class="thread-body">
            <div class="thread-top">
              <span class="user-tag">@user_{{ thread.authorUuid.split('-')[0] }}</span>
              <span class="time-stamp">{{ formatDate(thread.timestamp) }}</span>
            </div>
            <h3 class="thread-title">{{ thread.title }}</h3>
            <p class="thread-snippet">{{ thread.description }}</p>
            <div class="thread-footer">
              <span class="reply-hint">View discussion & replies</span>
              <span class="arrow-icon">→</span>
            </div>
          </div>
        </div>

        <div v-if="threads.length === 0" class="empty-state">
          <div class="empty-icon">💬</div>
          <p>This channel is quiet. Start the conversation!</p>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, onMounted, watch } from 'vue';
import { useRoute, useRouter } from 'vue-router';
import { useSocketStore } from '@/stores/socket';

const router = useRouter();
const route = useRoute();
const socketStore = useSocketStore();

const threads = ref([]);
const newThreadTitle = ref('');
const newThreadDesc = ref('');

const fetchThreads = () => {
  if (!socketStore.isConnected) return;
  threads.value = [];
  // Context is already synced by router guard, just request data
  socketStore.execute('list');
};

// Watch route params to reload when channel changes
watch(() => route.params.id, () => {
  fetchThreads();
});

// Listen for incoming messages
watch(() => socketStore.lastMessage, (msg) => {
  if (msg?.code === "200" && (msg.message === "THREAD" || msg.message === "THREAD_CREATED")) {
    const threadData = {
      uuid: msg.data[0],
      authorUuid: msg.data[1],
      timestamp: msg.data[2],
      title: msg.data[3],
      description: msg.data[4]
    };
    if (!threads.value.find(t => t.uuid === threadData.uuid)) {
      threads.value.push(threadData);
    }
  }
});

const handleCreateThread = () => {
  socketStore.execute(`create|${newThreadTitle.value}|${newThreadDesc.value}`);
  newThreadTitle.value = '';
  newThreadDesc.value = '';
};

const enterThread = (thread) => {
  router.push({
    name: 'thread-view',
    params: { threadUuid: thread.uuid },
    query: { title: thread.title }
  });
};

const formatDate = (ts) => {
  const date = new Date(ts * 1000);
  return date.toLocaleDateString([], { month: 'short', day: 'numeric', hour: '2-digit', minute: '2-digit' });
};

onMounted(() => {
  if (socketStore.isConnected) fetchThreads();
});
</script>

<style scoped>
/* Theme Variables match your ChannelCard */
.channel-view {
  background: #F7F8F0;
  min-height: 100vh;
  padding: 0 40px 40px 40px;
}

.channel-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 24px 0;
  position: sticky;
  top: 0;
  background: #F7F8F0;
  z-index: 10;
}

.back-link {
  background: none;
  border: none;
  color: #7AAACE;
  font-weight: 600;
  cursor: pointer;
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 0;
  margin-bottom: 8px;
}

.back-link:hover { color: #355872; }

.title-group { display: flex; align-items: center; gap: 10px; }
.hash { color: #7AAACE; font-size: 1.8rem; font-weight: 800; }
h1 { color: #355872; margin: 0; font-size: 1.8rem; font-weight: 800; }

.thread-count { 
  background: white; 
  padding: 6px 14px; 
  border-radius: 20px; 
  font-size: 12px; 
  color: #7AAACE; 
  border: 1px solid rgba(122, 170, 206, 0.2); 
}

.content-wrapper { max-width: 900px; margin: 0 auto; }

/* Compose Card Style */
.compose-section { margin-bottom: 40px; }
.compose-card { 
  background: white; 
  border-radius: 12px; 
  padding: 20px; 
  display: flex; 
  gap: 16px; 
  box-shadow: 0 4px 20px rgba(53, 88, 114, 0.05);
  border: 1px solid rgba(122, 170, 206, 0.1);
}

.avatar-placeholder {
  width: 40px; height: 40px; background: #9CD5FF; color: #355872;
  border-radius: 8px; display: flex; align-items: center; justify-content: center; font-weight: 800;
}

.input-stack { flex: 1; display: flex; flex-direction: column; gap: 12px; }
.title-input { 
  border: none; font-size: 1.1rem; font-weight: 600; color: #355872; outline: none;
}
.desc-input {
  border: none; resize: none; font-family: inherit; color: #7AAACE; outline: none; min-height: 40px;
}

.compose-footer { display: flex; justify-content: flex-end; padding-top: 10px; border-top: 1px solid #F7F8F0; }
.post-btn { 
  background: #355872; color: white; border: none; padding: 8px 24px; 
  border-radius: 6px; font-weight: 700; cursor: pointer; transition: opacity 0.2s;
}
.post-btn:disabled { opacity: 0.4; cursor: not-allowed; }

/* Thread Card Style - Matches ChannelCard */
.threads-list { display: flex; flex-direction: column; gap: 16px; }

.thread-card {
  background: white;
  border-radius: 12px;
  display: flex;
  cursor: pointer;
  transition: all 0.2s ease;
  border: 1px solid rgba(122, 170, 206, 0.2);
  overflow: hidden;
}

.thread-card:hover {
  transform: translateY(-2px);
  border-color: #7AAACE;
  box-shadow: 0 8px 24px rgba(53, 88, 114, 0.08);
}

.thread-accent { width: 6px; background: #9CD5FF; opacity: 0.6; }
.thread-card:hover .thread-accent { background: #355872; opacity: 1; }

.thread-body { padding: 20px; flex: 1; }
.thread-top { display: flex; justify-content: space-between; margin-bottom: 8px; }
.user-tag { color: #355872; font-weight: 700; font-size: 0.9rem; }
.time-stamp { color: #7AAACE; font-size: 0.8rem; }

.thread-title { margin: 0 0 8px 0; color: #355872; font-size: 1.2rem; }
.thread-snippet { color: #7AAACE; font-size: 0.95rem; line-height: 1.5; margin-bottom: 16px; }

.thread-footer { 
  display: flex; justify-content: space-between; align-items: center;
  padding-top: 12px; border-top: 1px solid #F7F8F0;
}
.reply-hint { font-size: 0.85rem; color: #7AAACE; font-weight: 600; }
.arrow-icon { color: #9CD5FF; font-weight: bold; }
.thread-card:hover .arrow-icon { color: #355872; transform: translateX(4px); }

.empty-state { text-align: center; padding: 60px; color: #7AAACE; }
.empty-icon { font-size: 3rem; margin-bottom: 10px; opacity: 0.3; }
</style>