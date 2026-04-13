<template>
  <div class="page-wrapper">
    <div class="login-box">
      <div class="header">
        <h2>Welcome</h2>
        <p>Please enter your details to sign in.</p>
      </div>

      <form @submit.prevent="handleLogin" class="login-form">
        <div class="input-wrapper">
          <label>Username</label>
          <input 
            type="text"
            v-model="form.username" 
            placeholder="e.g. alex.smith"
            required
            :disabled="isLoading"
          />
        </div>

        <p v-if="errorMessage" style="color: #ff4d4d; font-size: 0.8rem; margin-top: 10px;">
          {{ errorMessage }}
        </p>

        <button type="submit" class="submit-btn" :disabled="isLoading">
          {{ isLoading ? 'Connecting...' : 'Connect' }}
        </button>
      </form>
    </div>
  </div>
</template>

<script setup>
import { reactive, ref, watch } from 'vue';
import { useRouter } from 'vue-router';
import { useSocketStore } from '@/stores/socket';

const router = useRouter();
const socketStore = useSocketStore();

const isLoading = ref(false);
const errorMessage = ref('');

const form = reactive({ username: '' });

const handleLogin = () => {
  errorMessage.value = '';
  isLoading.value = true;
  
  // 1. Clear the old message so the watch is guaranteed to fire on the new one
  socketStore.lastMessage = null; 
  
  socketStore.connect(form.username);

  // 2. Safety Timeout: If server doesn't respond in 5 seconds, let user try again
  setTimeout(() => {
    if (isLoading.value) {
      isLoading.value = false;
      errorMessage.value = "Connection timeout. Is the server running?";
    }
  }, 5000);
};

watch(() => socketStore.lastMessage, (newMsg) => {
  if (!newMsg) return;

  if (newMsg.code === "200") {
    if (newMsg.message === "LOGIN" || newMsg.message === "OK") {
      isLoading.value = false; // Stop loading before navigating
      router.push('/dashboard/teams');
    }
  } else if (parseInt(newMsg.code) >= 300) {
    errorMessage.value = `Server says: ${newMsg.message}`;
    isLoading.value = false;
  }
}, { deep: true });
</script>

<style scoped>
:root {
  --deep-blue: #355872;      /* Primary/Logo/Buttons */
  --mid-blue: #7AAACE;       /* Hover states/Accents */
  --sky-blue: #9CD5FF;       /* Focus rings/Selection */
  --off-white: #F7F8F0;      /* Background */
  --pure-white: #ffffff;     /* Card background */
  --text-main: #2c3e50;
  --text-muted: #6b7c93;
}

.page-wrapper {
  height: 100vh;
  display: flex;
  align-items: center;
  justify-content: center;
  background-color: #F7F8F0;
  font-family: 'Inter', -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
}

.login-box {
  background: #ffffff;
  padding: 40px;
  border-radius: 16px;
  width: 100%;
  max-width: 400px;
  box-shadow: 0 10px 30px rgba(53, 88, 114, 0.08);
  border: 1px solid rgba(122, 170, 206, 0.1);
}

.header {
  text-align: center;
  margin-bottom: 32px;
}

.app-name {
  font-weight: 800;
  font-size: 22px;
  color: #355872;
  letter-spacing: -0.5px;
}

h2 {
  color: #355872;
  font-size: 24px;
  font-weight: 700;
  margin: 0;
}

p {
  color: #6b7c93;
  font-size: 14px;
  margin-top: 8px;
}

.login-form {
  display: flex;
  flex-direction: column;
  gap: 22px;
}

.input-wrapper {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.label-row {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

label {
  font-size: 13px;
  font-weight: 600;
  color: #355872;
}

input {
  padding: 14px 16px;
  border: 2px solid #edf1f5;
  border-radius: 10px;
  font-size: 15px;
  transition: all 0.25s ease;
  background: #fafbfc;
}

input:focus {
  outline: none;
  border-color: #7AAACE;
  background: #ffffff;
  box-shadow: 0 0 0 4px rgba(156, 213, 255, 0.25);
}

.submit-btn {
  background: #355872;
  color: white;
  padding: 14px;
  border: none;
  border-radius: 10px;
  font-size: 16px;
  font-weight: 600;
  cursor: pointer;
  transition: all 0.2s;
  margin-top: 8px;
}

.submit-btn:hover {
  background: #7AAACE;
  transform: translateY(-1px);
}

.submit-btn:active {
  transform: translateY(0);
}

.footer {
  margin-top: 32px;
  text-align: center;
  font-size: 14px;
  color: #6b7c93;
}

.footer a {
  color: #355872;
  text-decoration: none;
  font-weight: 700;
}

.footer a:hover {
  text-decoration: underline;
}
</style>