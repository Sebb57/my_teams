<template>
  <div class="chat-window">
    <header class="chat-header">
      <div class="header-info">
        <h3>{{ user.name }}</h3>
        <p class="status">{{ user.status }}</p>
      </div>
    </header>

    <div class="messages-container" ref="scrollContainer">
      <div 
        v-for="(msg, i) in messages" 
        :key="i" 
        :class="['bubble-wrapper', msg.sender === 'me' ? 'sent' : 'received']"
      >
        <div class="bubble">
          {{ msg.text }}
          <span class="timestamp">{{ formatTime(msg.timestamp) }}</span>
        </div>
      </div>
    </div>

    <div class="input-container">
      <input 
        v-model="text" 
        @keyup.enter="handleSend" 
        placeholder="Write a message..." 
      />
      <button @click="handleSend" :disabled="!text.trim()">
        <span class="send-icon">➤</span>
      </button>
    </div>
  </div>
</template>

<script setup>
import { ref, watch, nextTick } from 'vue';

const props = defineProps(['user', 'messages']);
const emit = defineEmits(['send']);
const text = ref('');
const scrollContainer = ref(null);

const handleSend = () => {
  if (!text.value.trim()) return;
  emit('send', text.value);
  text.value = '';
};

const formatTime = (ts) => new Date(ts * 1000).toLocaleTimeString([], { hour: '2-digit', minute: '2-digit' });

// Auto-scroll logic
watch(() => props.messages.length, () => {
  nextTick(() => {
    if (scrollContainer.value) {
      scrollContainer.value.scrollTop = scrollContainer.value.scrollHeight;
    }
  });
});
</script>

<style scoped>
.chat-window {
  flex: 1;
  display: flex;
  flex-direction: column;
  background: var(--pure-white);
  border-radius: 16px;
  box-shadow: 0 4px 20px rgba(0,0,0,0.05);
  overflow: hidden;
}

.chat-header {
  padding: 16px 24px;
  border-bottom: 1px solid #eee;
  background: var(--pure-white);
}

.header-info h3 { margin: 0; color: var(--text-main); }
.header-info .status { font-size: 0.8rem; color: var(--text-muted); margin: 0; }

.messages-container {
  flex: 1;
  padding: 24px;
  overflow-y: auto;
  display: flex;
  flex-direction: column;
  gap: 12px;
  background: #fdfdfd;
}

.bubble-wrapper { display: flex; width: 100%; }
.bubble-wrapper.sent { justify-content: flex-end; }

.bubble {
  max-width: 65%;
  padding: 10px 16px;
  border-radius: 18px;
  position: relative;
  font-size: 0.95rem;
  line-height: 1.4;
}

.sent .bubble {
  background: var(--deep-blue);
  color: white;
  border-bottom-right-radius: 4px;
}

.received .bubble {
  background: #f0f2f5;
  color: var(--text-main);
  border-bottom-left-radius: 4px;
}

.timestamp {
  display: block;
  font-size: 0.7rem;
  margin-top: 4px;
  opacity: 0.7;
  text-align: right;
}

.input-container {
  padding: 16px 24px;
  display: flex;
  gap: 12px;
  background: var(--pure-white);
  border-top: 1px solid #eee;
}

.input-container input {
  flex: 1;
  border: 1px solid #ddd;
  border-radius: 25px;
  padding: 10px 20px;
  outline: none;
  transition: border 0.2s;
}

.input-container input:focus { border-color: var(--mid-blue); }

.input-container button {
  background: var(--deep-blue);
  color: white;
  border: none;
  width: 42px;
  height: 42px;
  border-radius: 50%;
  cursor: pointer;
  display: flex;
  align-items: center;
  justify-content: center;
  transition: transform 0.2s;
}

.input-container button:hover:not(:disabled) {
  background: var(--mid-blue);
  transform: scale(1.05);
}
</style>