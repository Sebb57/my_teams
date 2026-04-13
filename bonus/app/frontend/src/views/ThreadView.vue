<template>
  <div class="thread-container">
    <header class="thread-header">
      <button @click="$router.back()" class="back-link">
        <span class="icon">←</span> Back to Channel
      </button>
      <h1 class="thread-title">{{ $route.query.title || 'Discussion Thread' }}</h1>
    </header>

    <div class="comments-wrapper">
      <transition-group name="list" tag="div" class="comments-list">
        <div v-for="reply in replies" :key="reply.timestamp" class="reply-card">
          <div class="reply-avatar">
            {{ reply.authorUuid.charAt(0).toUpperCase() }}
          </div>
          <div class="reply-content">
            <div class="reply-meta">
              <span class="author-name">User {{ reply.authorUuid.split('-')[0] }}</span>
              <span class="dot">•</span>
              <span class="timestamp">{{ formatTime(reply.timestamp) }}</span>
            </div>
            <p class="message-text">{{ reply.content }}</p>
          </div>
        </div>
      </transition-group>

      <div v-if="replies.length === 0" class="empty-state">
        No replies yet. Be the first to chime in!
      </div>
    </div>

    <footer class="reply-footer">
      <div class="input-container">
        <textarea 
          v-model="newReply" 
          placeholder="Write a reply..." 
          @keydown.enter.ctrl="postReply"
        ></textarea>
        <div class="input-actions">
          <span class="hint">Press Ctrl + Enter to send</span>
          <button 
            @click="postReply" 
            :disabled="!newReply.trim()" 
            class="send-btn"
          >
            Post Reply
          </button>
        </div>
      </div>
    </footer>
  </div>
</template>

<script setup>
import { ref, onMounted, watch, nextTick } from 'vue';
import { useRoute } from 'vue-router';
import { useSocketStore } from '@/stores/socket';

const route = useRoute();
const socketStore = useSocketStore();
const replies = ref([]);
const newReply = ref('');

const formatTime = (ts) => {
  return new Date(ts * 1000).toLocaleTimeString([], { 
    hour: '2-digit', 
    minute: '2-digit' 
  });
};

const fetchReplies = () => {
  replies.value = [];
  // Context is already synced by router guard, just request data
  socketStore.execute('list');
};

// Watch route params to reload when thread changes
watch(() => route.params.threadUuid, () => {
  fetchReplies();
});

// Listen for incoming messages
watch(() => socketStore.lastMessage, (msg) => {
  if (!msg) return;
  if (msg.code === "200" && (msg.message === "REPLY" || msg.message === "REPLY_CREATED")) {
    replies.value.push({
      threadUuid: msg.data[0],
      authorUuid: msg.data[1],
      timestamp: msg.data[2],
      content: msg.data[3]
    });

    // Scroll to bottom when new reply arrives
    nextTick(() => {
      const container = document.querySelector('.comments-wrapper');
      if (container) {
        container.scrollTo({ 
          top: container.scrollHeight, 
          behavior: 'smooth' 
        });
      }
    });
  }
});

const postReply = () => {
  if (!newReply.value.trim()) return;
  socketStore.execute(`create|${newReply.value}`);
  newReply.value = '';
};

onMounted(() => {
  if (socketStore.isConnected) fetchReplies();
});
</script>

<style scoped>
/* Variables Integrated from Palette */
:root {
  --deep-blue: #355872;
  --mid-blue: #7AAACE;
  --sky-blue: #9CD5FF;
  --off-white: #F7F8F0;
  --pure-white: #ffffff;
  --text-main: #2c3e50;
  --text-muted: #6b7c93;
}


.thread-container {
  display: flex;
  flex-direction: column;
  height: 90vh;
  width: 100%;
  background: var(--off-white);
}

/* Header */
.thread-header {
  background: #ffffff;
  padding: 2rem 1rem;
  border-bottom: 1px solid rgba(53, 88, 114, 0.1);
  position: sticky;
  top: 0;
  z-index: 10;
}

.back-link {
  background: none;
  border: none;
  color: #7AAACE; /* --mid-blue */
  font-weight: 600;
  cursor: pointer;
  padding: 0;
  margin-bottom: 1rem;
  transition: color 0.2s;
  display: flex;
  align-items: center;
  gap: 8px;
}

.back-link:hover { color: #355872; }

.thread-title {
  max-width: 900px;
  margin: 0 auto;
  font-size: 1.75rem;
  font-weight: 800;
  color: #355872;
}

.comments-wrapper {
  flex: 1;
  overflow-y: auto;
  padding: 2rem; /* Add your internal spacing here */
}

.reply-card {
  background: #ffffff;
  border-radius: 12px;
  padding: 1.25rem;
  margin-bottom: 1rem;
  display: flex;
  gap: 1rem;
  box-shadow: 0 2px 4px rgba(0,0,0,0.02);
  border: 1px solid transparent;
  transition: transform 0.2s;
}

.reply-card:hover {
  transform: translateY(-2px);
  border-color: #9CD5FF;
}

.reply-avatar {
  width: 40px;
  height: 40px;
  background: #7AAACE;
  color: white;
  border-radius: 50%;
  display: flex;
  align-items: center;
  justify-content: center;
  font-weight: bold;
  flex-shrink: 0;
}

.reply-meta {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-bottom: 0.5rem;
}

.author-name { font-weight: 700; color: #355872; font-size: 0.9rem; }
.dot { color: #9CD5FF; }
.timestamp { color: #6b7c93; font-size: 0.8rem; }
.message-text { line-height: 1.6; margin: 0; white-space: pre-wrap; }

.reply-footer {
  background: white;
  padding: 1.5rem;
  border-top: 1px solid rgba(156, 213, 255, 0.4);
  z-index: 5;
  flex-shrink: 0;
}

.input-container {
  max-width: 900px;
  margin: 0 auto;
  display: flex;
  flex-direction: column;
  gap: 0.75rem;
}

textarea {
  width: 100%;
  height: 80px;
  padding: 1rem;
  border-radius: 10px;
  border: 2px solid #F7F8F0;
  background: #F7F8F0;
  resize: none;
  font-family: inherit;
  transition: all 0.2s;
}

textarea:focus {
  outline: none;
  background: white;
  border-color: #9CD5FF;
  box-shadow: 0 0 0 4px rgba(156, 213, 255, 0.2);
}

.input-actions {
  display: flex;
  justify-content: flex-end;
  align-items: center;
  gap: 1.5rem;
}

.hint { font-size: 0.75rem; color: #6b7c93; }

.send-btn {
  background: #355872;
  color: white;
  border: none;
  padding: 0.75rem 1.5rem;
  border-radius: 8px;
  font-weight: 600;
  cursor: pointer;
  transition: all 0.2s;
}

.send-btn:hover:not(:disabled) {
  background: #7AAACE;
  transform: translateY(-1px);
}

.send-btn:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

/* Animations */
.list-enter-active, .list-leave-active { transition: all 0.4s ease; }
.list-enter-from { opacity: 0; transform: translateX(30px); }

.empty-state {
  text-align: center;
  padding: 4rem;
  color: #6b7c93;
  font-style: italic;
}
</style>