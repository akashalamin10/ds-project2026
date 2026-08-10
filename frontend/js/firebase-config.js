const firebaseConfig = {
  apiKey: "AIzaSyCBAqcNCLI7k8jYc6QzeAlOpozG18F9By4",
  authDomain: "ds-project-3353c.firebaseapp.com",
  projectId: "ds-project-3353c",
  storageBucket: "ds-project-3353c.firebasestorage.app",
  messagingSenderId: "973182374597",
  appId: "1:973182374597:web:de788980c5d142144d56ac",
  measurementId: "G-J6VZQ1C20P"
};


window.SMS_API_BASE_URL = "https://ds-project-v2.onrender.com";

firebase.initializeApp(firebaseConfig);
const auth = firebase.auth();
const db = firebase.firestore();
