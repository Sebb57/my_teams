<template>
  <router-view />
</template>

<script setup>
import { onMounted } from 'vue';
import { useSocketStore } from '@/stores/socket';

const socketStore = useSocketStore();

onMounted(() => {
  const savedUser = localStorage.getItem('myTeams_user');
  if (savedUser && !socketStore.isConnected) {
    console.log("Persistence: Restoring session for", savedUser);
    socketStore.connect(savedUser);
  }
});
</script>
<!-- 
<script>
export default {
  name: 'App'
}
</script> -->

<style>
#app {
  font-family: 'Inter', Avenir, Helvetica, Arial, sans-serif;
  -webkit-font-smoothing: antialiased;
  -moz-osx-font-smoothing: grayscale;
  color: #2c3e50;
  margin: 0;
  padding: 0;
}

body {
  margin: 0;
  background-color: #F7F8F0;
}
</style>